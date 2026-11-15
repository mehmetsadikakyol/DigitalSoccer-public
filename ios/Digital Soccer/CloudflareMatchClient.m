//
//  CloudflareMatchClient.m
//  Digital Soccer
//

#import "CloudflareMatchClient.h"
#import "msAengineInterface.h"

static NSString * const kMatchURLString = @"wss://digitaldashgames.com/services/digitalsoccer/match";
static const int kMsgTypeInit = 2;

@interface CloudflareMatchClient ()

// atomic, not nonatomic: these are written on the main thread (connect/close/
// cpuFallbackFired/onMatchedWithPlayerId) and read on the WebSocket task's background
// delivery thread (listen's completion handler) - nonatomic gave no memory-visibility
// guarantee across that thread hop, so a stale read could see closing/matched still at
// their old values right after being changed, misrouting handleDisconnected down the
// wrong branch. This is very likely also what caused the earlier release-build-only
// auto-match freeze (optimized builds make stale cross-thread reads far more likely).
@property (atomic, strong) NSURLSession *session;
@property (atomic, strong) NSURLSessionWebSocketTask *task;
@property (atomic, strong) NSString *opponentId;
@property (atomic, assign) BOOL matched;
@property (atomic, assign) BOOL closing;

@property (nonatomic, strong) NSTimer *cpuFallbackTimer;
@property (nonatomic, assign) int cpuShotScheduledForIndex;

@end

@implementation CloudflareMatchClient

- (void)connect
{
    NSLog(@"[CFDIAG] connect() called, existing task=%@", self.task);

    self.closing = NO;
    self.matched = NO;
    self.opponentId = nil;

    self.session = [NSURLSession sessionWithConfiguration:[NSURLSessionConfiguration defaultSessionConfiguration]];
    NSURL *url = [NSURL URLWithString:kMatchURLString];
    self.task = [self.session webSocketTaskWithURL:url];
    [self.task resume];
    NSLog(@"[CFDIAG] task created and resumed, state=%ld", (long)self.task.state);
    [self listen];

    self.cpuShotScheduledForIndex = -1;
    [self.cpuFallbackTimer invalidate];
    NSTimeInterval cpuFallbackDelay = 50.0 + arc4random_uniform(10);
    self.cpuFallbackTimer = [NSTimer scheduledTimerWithTimeInterval:cpuFallbackDelay
                                                               target:self
                                                             selector:@selector(cpuFallbackFired)
                                                             userInfo:nil
                                                              repeats:NO];
}

- (void)cpuFallbackFired
{
    self.cpuFallbackTimer = nil;
    if (self.matched) return;

    // Marks this task's already-armed receive as stale before cancelling it, so the
    // cancellation error it delivers a moment later is ignored instead of clobbering the
    // matched/opponentId state this method is about to set up for the CPU match.
    self.closing = YES;
    self.matched = YES;
    if (self.task != nil)
    {
        [self.task cancelWithCloseCode:NSURLSessionWebSocketCloseCodeNormalClosure reason:nil];
        self.task = nil;
    }

    [msAengineInterface injectCpuMatch];
    self.pendingRivalInfo = YES;
}

- (void)listen
{
    NSLog(@"[CFDIAG] listen() arming receive, task state=%ld", (long)self.task.state);
    __weak typeof(self) weakSelf = self;
    [self.task receiveMessageWithCompletionHandler:^(NSURLSessionWebSocketMessage * _Nullable message, NSError * _Nullable error) {
        __strong typeof(weakSelf) strongSelf = weakSelf;
        if (strongSelf == nil || strongSelf.closing) return;

        if (error != nil)
        {
            NSLog(@"[CFDIAG] receive error: %@", error);
            dispatch_async(dispatch_get_main_queue(), ^{
                [strongSelf handleDisconnected];
            });
            return;
        }

        NSLog(@"[CFDIAG] received message type=%ld", (long)message.type);

        // handleControlMessage:/handleGameMessage: call straight into the shared C++
        // engine (sendString/getNetwotkMsg/getInt/sendNetwotkMsg), which is only safe
        // to touch from the main thread - the same thread footballCraftApp::step()
        // runs on every frame. This completion handler fires on the WebSocket task's
        // own background delivery queue, so hop to main before touching any of that.
        // This is the real cause of the auto-match freeze the earlier `atomic` fix
        // didn't reach: that only made this wrapper's own ivars thread-safe, not the
        // C++ globals onMatchedWithPlayerId writes/reads, so the main thread's
        // footballCraftApp::step() could race a torn/stale view of the match state
        // and never observe it, leaving the countdown stuck forever.
        dispatch_async(dispatch_get_main_queue(), ^{
            if (message.type == NSURLSessionWebSocketMessageTypeString)
            {
                [strongSelf handleControlMessage:message.string];
            }
            else if (message.type == NSURLSessionWebSocketMessageTypeData)
            {
                [strongSelf handleGameMessage:message.data];
            }
        });

        [strongSelf listen];
    }];
}

- (void)handleControlMessage:(NSString *)text
{
    NSLog(@"[CFDIAG] control message: %@", text);
    NSData *jsonData = [text dataUsingEncoding:NSUTF8StringEncoding];
    NSDictionary *obj = [NSJSONSerialization JSONObjectWithData:jsonData options:0 error:nil];
    if (obj == nil) return;

    NSString *type = obj[@"type"];
    if ([type isEqualToString:@"matched"])
    {
        [self onMatchedWithPlayerId:obj[@"playerId"] opponentId:obj[@"opponentId"]];
    }
    else if ([type isEqualToString:@"opponent-left"])
    {
        [self handleDisconnected];
    }
}

- (void)onMatchedWithPlayerId:(NSString *)myId opponentId:(NSString *)opponentId
{
    NSLog(@"[CFDIAG] matched! myId=%@ opponentId=%@", myId, opponentId);
    [self.cpuFallbackTimer invalidate];
    self.cpuFallbackTimer = nil;

    self.matched = YES;
    self.opponentId = opponentId;

    [msAengineInterface sendString:61 :myId];

    unsigned char *msg = [msAengineInterface getNetwotkMsg:2];
    int len = [msAengineInterface getInt:89];
    if (msg != NULL && len > 0)
    {
        [self sendBinary:[NSData dataWithBytes:(const void *)msg length:len]];
    }
}

- (void)handleGameMessage:(NSData *)data
{
    if (self.opponentId == nil) return;

    int len = (int)data.length;
    unsigned char *pdata = (unsigned char *)[data bytes];

    int type = 0;
    if (len >= 4)
    {
        type = ((pdata[0] & 0xFF) << 24) | ((pdata[1] & 0xFF) << 16) | ((pdata[2] & 0xFF) << 8) | (pdata[3] & 0xFF);
    }

    [msAengineInterface sendNetwotkMsg:pdata :len :self.opponentId];

    if (type == kMsgTypeInit)
    {
        // Don't generate the rival texture here - this callback runs on the WebSocket
        // task's background delivery thread, but the texture generation below draws
        // with UIKit and uploads to the GL context owned by the main/render thread.
        // Defer it to GameViewController's postUpdate, same as Android defers to its
        // next GL frame via mSendRivalNickName.
        self.pendingRivalInfo = YES;
    }
}

- (void)sendShotConfirm
{
    if ([msAengineInterface getInt:63] != 0) return; // CPU match - nothing to send, no real peer
    if (self.task == nil || !self.matched) return;

    unsigned char *msg = [msAengineInterface getNetwotkMsg:3];
    int len = [msAengineInterface getInt:90];
    if (msg == NULL || len <= 0) return;

    [self sendBinary:[NSData dataWithBytes:(const void *)msg length:len]];
}

- (void)pollCpuTurn
{
    if ([msAengineInterface getInt:63] == 0) return; // not a CPU match
    if ([msAengineInterface getInt:9] != 11) return; // not ShotWatchStatus
    if ([msAengineInterface getInt:65] != 0) return; // it's our turn, not the CPU's

    int shotIndex = [msAengineInterface getInt:78];
    if (shotIndex == self.cpuShotScheduledForIndex) return;

    self.cpuShotScheduledForIndex = shotIndex;

    NSTimeInterval thinkDelay = 2.0 + (arc4random_uniform(300) / 100.0);
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(thinkDelay * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
        if ([msAengineInterface getInt:63] == 0) return; // left the match while waiting
        [msAengineInterface injectCpuShot];
    });
}

- (void)sendBinary:(NSData *)data
{
    NSURLSessionWebSocketMessage *message = [[NSURLSessionWebSocketMessage alloc] initWithData:data];
    [self.task sendMessage:message completionHandler:^(NSError * _Nullable error) {
        // fire-and-forget, matching the existing sendDataToAllPlayers style elsewhere in this codebase
    }];
}

- (void)handleDisconnected
{
    NSLog(@"[CFDIAG] handleDisconnected closing=%d matched=%d", self.closing, self.matched);
    if (!self.closing)
    {
        if (!self.matched)
        {
            // couldn't find/reach an opponent - matches Android's MSG_CREATE_GAME_FAILED handling
            [msAengineInterface sendInt:62 :1];
        }
        else
        {
            // opponent dropped mid-match - MSG_PEER_LEFT, same signal GKMatch's
            // didChangeState:GKPlayerStateDisconnected used to send
            [msAengineInterface sendInt:72 :1];
        }
    }
    self.matched = NO;
    self.opponentId = nil;
}

- (void)close
{
    [self.cpuFallbackTimer invalidate];
    self.cpuFallbackTimer = nil;
    [msAengineInterface sendInt:63 :0];

    self.closing = YES;
    if (self.task != nil)
    {
        [self.task cancelWithCloseCode:NSURLSessionWebSocketCloseCodeNormalClosure reason:nil];
        self.task = nil;
    }
    self.matched = NO;
    self.opponentId = nil;
}

@end
