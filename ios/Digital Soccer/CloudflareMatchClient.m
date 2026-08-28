//
//  CloudflareMatchClient.m
//  Digital Soccer
//

#import "CloudflareMatchClient.h"
#import "msAengineInterface.h"

static NSString * const kMatchURLString = @"wss://digitaldashgames.com/services/digitalsoccer/match";
static const int kMsgTypeInit = 2;

@interface CloudflareMatchClient ()

@property (nonatomic, strong) NSURLSession *session;
@property (nonatomic, strong) NSURLSessionWebSocketTask *task;
@property (nonatomic, strong) NSString *opponentId;
@property (nonatomic, assign) BOOL matched;
@property (nonatomic, assign) BOOL closing;

@end

@implementation CloudflareMatchClient

- (void)connect
{
    self.closing = NO;
    self.matched = NO;
    self.opponentId = nil;

    self.session = [NSURLSession sessionWithConfiguration:[NSURLSessionConfiguration defaultSessionConfiguration]];
    NSURL *url = [NSURL URLWithString:kMatchURLString];
    self.task = [self.session webSocketTaskWithURL:url];
    [self.task resume];
    [self listen];
}

- (void)listen
{
    __weak typeof(self) weakSelf = self;
    [self.task receiveMessageWithCompletionHandler:^(NSURLSessionWebSocketMessage * _Nullable message, NSError * _Nullable error) {
        __strong typeof(weakSelf) strongSelf = weakSelf;
        if (strongSelf == nil) return;

        if (error != nil)
        {
            [strongSelf handleDisconnected];
            return;
        }

        if (message.type == NSURLSessionWebSocketMessageTypeString)
        {
            [strongSelf handleControlMessage:message.string];
        }
        else if (message.type == NSURLSessionWebSocketMessageTypeData)
        {
            [strongSelf handleGameMessage:message.data];
        }

        [strongSelf listen];
    }];
}

- (void)handleControlMessage:(NSString *)text
{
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
    if (self.task == nil || !self.matched) return;

    unsigned char *msg = [msAengineInterface getNetwotkMsg:3];
    int len = [msAengineInterface getInt:90];
    if (msg == NULL || len <= 0) return;

    [self sendBinary:[NSData dataWithBytes:(const void *)msg length:len]];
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
