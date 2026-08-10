//
//  GameViewController.m
//  Racing Garage
//
//  Created by Digital Dash on 2.06.2016.
//  Copyright © 2016 Digital Dash. All rights reserved.
//

#import "GameViewController.h"
#import "msAengineInterface.h"
#import "GADBannerView.h"
#import "GADInterstitial.h"
#import <Chartboost/Chartboost.h>
#import <Chartboost/CBAnalytics.h>
#import <Chartboost/CBInPlay.h>


bool mChartInited = false;

@interface GameViewController () {
}
@property (strong, nonatomic) EAGLContext *context;
@property (strong, nonatomic) GLKBaseEffect *effect;
@property(nonatomic, strong) GADInterstitial *interstitial;

- (void)setupGL;
- (void)tearDownGL;
- (void)postUpdate;


@property (nonatomic, strong) NSString *leaderboardIdentifier;

// It updates the default leaderboard by reporting the player's score when a game ends.
-(void)reportScore : (NSString*) leaderBoardId : (int64_t) scoreP;

-(void)reportScores;

-(void)retrieveSavedGames;

-(void)saveGame;

-(void)loadGame;

-(void)doInternetProcess;

-(void)showLeaderboard;

-(void)showAchievements;

-(void)updateAchievements;

-(void)updateAchievement : (NSString*) achievementId : (int) index;

-(void)findAutoMatch : (int)numPlayers;

-(void)closeRoom;

-(void)sendShootConfrimData;

-(void)sendNetworkInitInfo;

-(void)retreivePlayerInfos;

-(void)sendScreenShot;


- (UIImage *)drawGlToImage;

@property (nonatomic, strong) NSString* mOwnerId;

@end

@implementation GameViewController

@synthesize adBanner = adBanner_;

- (void)viewDidLoad
{
    [super viewDidLoad];
    
    self->mUsesSensors = false;
    
    self.context = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES2];
    
    if (!self.context) {
        NSLog(@"Failed to create ES context");
    }
    
    GLKView *view = (GLKView *)self.view;
    view.context = self.context;
    view.drawableDepthFormat = GLKViewDrawableDepthFormat24;
    
    
    self.view.multipleTouchEnabled=YES;
    
    // set save path
    NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
    NSString *savePath = ([paths count] > 0) ? [paths objectAtIndex:0] : nil;
    
    NSBundle *b = [NSBundle mainBundle];
    NSString *dir = [b resourcePath];
    NSArray *parts = [NSArray arrayWithObjects:
                      dir,  (void *)nil];
    NSString *path = [NSString pathWithComponents:parts];
    
    NSString *udid = [NSString stringWithFormat:@"%@%@", @"IOS", [[[UIDevice currentDevice] identifierForVendor] UUIDString]];
    NSLog(@"uuid : %@", udid);
    
    
    // country
    NSLocale *locale = [NSLocale currentLocale];
    NSString *mCountry = [locale objectForKey: NSLocaleCountryCode];
    
    
    [msAengineInterface createApp:path :udid:mCountry:savePath];
    
    /////////////////////////////////////////////////////////////////////////////////////////
    // create components
    
    CGRect screenBound = [[UIScreen mainScreen] bounds];
    CGSize screenSize = screenBound.size;
    int screenWidth = screenSize.height;
    int screenHeight = screenSize.width;
    if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
    {
        screenHeight  = screenSize.height;
        screenWidth = screenSize.width;
    }
    
    
    textNickname = [[UITextField alloc] initWithFrame:CGRectMake(0.6858f * screenWidth, 0.34 * screenHeight, 0.24 * screenWidth, 0.1 * screenHeight)];
    
    textNickname.contentVerticalAlignment = UIControlContentVerticalAlignmentCenter;
    
    textNickname.contentHorizontalAlignment = UIControlContentHorizontalAlignmentRight;
    
    
    textNickname.layer.backgroundColor = [UIColor colorWithRed: 1 green: 1 blue: 1 alpha:0.9].CGColor;
    
    textNickname.text = [msAengineInterface getWideString:5];
    
    [textNickname addTarget:self action:@selector(onNicknameEntered:) forControlEvents:UIControlEventEditingDidEndOnExit];
    
    [textNickname addTarget:self action:@selector(onNicknameChanged:) forControlEvents:UIControlEventEditingChanged];
    
    [textNickname addTarget:self action:@selector(onNicknameLeaved:) forControlEvents:UIControlEventEditingDidEnd];
    
    [self.view addSubview:textNickname];
    
    textNickname.hidden = YES;
    
    
    textTeamname = [[UITextField alloc] initWithFrame:CGRectMake(0.6858f * screenWidth, 0.34 * screenHeight, 0.24 * screenWidth, 0.1 * screenHeight)];
    
    textTeamname.contentVerticalAlignment = UIControlContentVerticalAlignmentCenter;
    
    textTeamname.contentHorizontalAlignment = UIControlContentHorizontalAlignmentRight;
    
    
    textTeamname.layer.backgroundColor = [UIColor colorWithRed: 1 green: 1 blue: 1 alpha:0.9].CGColor;
    
    textTeamname.text = [msAengineInterface getWideString:29];
    
    [textTeamname addTarget:self action:@selector(onTeamnameEntered:) forControlEvents:UIControlEventEditingDidEndOnExit];
    
    [textTeamname addTarget:self action:@selector(onTeamnameChanged:) forControlEvents:UIControlEventEditingChanged];
    
    [textTeamname addTarget:self action:@selector(onTeamnameLeaved:) forControlEvents:UIControlEventEditingDidEnd];
    
    [self.view addSubview:textTeamname];
    
    textTeamname.hidden = YES;
    
    /////////////////////////////////////////////////////////////////////////////////////////
    if (mUsesSensors)
    {
        motionManager = [[CMMotionManager alloc] init];
        motionManager.accelerometerUpdateInterval = 0.033;
        mSensorRegistered = false;
    }
 
    
    for(int i = 0; i < 4; i++)
        mTouches[i] = nil;
    
    /////////////////////////////////////////////////////////////////////////////////////////
    [self setupGL];
    
    if ([self respondsToSelector:@selector(setNeedsStatusBarAppearanceUpdate)]) {
        // iOS 7
        [self performSelector:@selector(setNeedsStatusBarAppearanceUpdate)];
    } else {
        // iOS 6
        [[UIApplication sharedApplication] setStatusBarHidden:YES withAnimation:UIStatusBarAnimationSlide];
    }
    
    mInAppController[0] = [[InAppPurchaseController alloc] init : @"newiap_digitalsoccer_125000_gold"];
    [mInAppController[0] loadProductsInfo];
    
    mInAppController[1] = [[InAppPurchaseController alloc] init : @"newiap_digitalsoccer_250000_gold"];
    [mInAppController[1] loadProductsInfo];
    
    mInAppController[2] = [[InAppPurchaseController alloc] init : @"newiap_digitalsoccer_500000_gold"];
    [mInAppController[2] loadProductsInfo];
    
    mInAppController[3] = [[InAppPurchaseController alloc] init : @"newiap_digitalsoccer_1250000_gold"];
    [mInAppController[3] loadProductsInfo];
    
    mInAppController[4] = [[InAppPurchaseController alloc] init : @"newiap_digitalsoccer_2500000_gold"];
    [mInAppController[4] loadProductsInfo];
    
    mInAppController[5] = [[InAppPurchaseController alloc] init : @"newiap_digitalsoccer_5000000_gold"];
    [mInAppController[5] loadProductsInfo];
    
    
    // if ! pro version
    if ([msAengineInterface getInt:45] == 0)
    {
        // ads
        {
            self.adBanner = [[GADBannerView alloc]
                             initWithAdSize:kGADAdSizeSmartBannerLandscape];
            self.adBanner.adUnitID = @"ca-app-pub-2521663686789318/2587716788";
            self.adBanner.delegate = self;
            [self.adBanner setRootViewController:self];
            [self.view addSubview:self.adBanner];
            //self.adBanner.center = CGPointMake(self.view.center.x, self.adBanner.center.y);
            GADRequest *r = [[GADRequest alloc] init];
            
            [self.adBanner loadRequest:r];
            
            self.adBanner.hidden = YES;
        }
        {
            self.interstitial = [self createAndLoadInterstitial];
        }
    }
    else
    {
        self.adBanner = nil;
        self.interstitial = nil;
    }
    
    
    if (mChartInited == true)
    {
        [msAengineInterface sendInt:31:1];
    
        [Chartboost cacheRewardedVideo:CBLocationHomeScreen];
        [Chartboost cacheMoreApps:CBLocationHomeScreen];
        if ([msAengineInterface getInt:45] == 0)
            [Chartboost cacheInterstitial:CBLocationHomeScreen];
    }


    
    
    mOrientationFactor = 1.0;
    
   
    

    mSignedIn = false;
    mSignInOperationActive = false;
    mMatchStarted = false;
    mRoomClosed = true;
    _leaderboardIdentifier = @"";
    
    [self authenticateLocalPlayer];
    
    self.mScoreRefresher = [[ScoreRefresher alloc]init];
    
    [self doInternetProcess];
    
}

- (void) doInternetProcess
{
    mLastScoreCheckTime = [[NSDate date] timeIntervalSince1970];
    
    // create a dispatch queue, first argument is a C string (note no "@"), second is always NULL
    dispatch_queue_t jsonParsingQueue = dispatch_queue_create("jsonParsingQueue", NULL);
    
    // execute a task on that queue asynchronously
    dispatch_async(jsonParsingQueue, ^{
        
        [self.mScoreRefresher execute];
        
        
        // once this is done, if you need to you can call
        // some code on a main thread (delegates, notifications, UI updates...)
        dispatch_async(dispatch_get_main_queue(), ^{
            
            //[self updateComponentsWithNewData];
            
        });
    });
    
    // release the dispatch queue
    //dispatch_release(jsonParsingQueue);
}


- (GADInterstitial *)createAndLoadInterstitial {
    
    GADInterstitial *interstitial =
    [[GADInterstitial alloc] initWithAdUnitID:@"ca-app-pub-2521663686789318/7017916382"];
    interstitial.delegate = self;
    [interstitial loadRequest:[GADRequest request]];
    [msAengineInterface sendInt:43 : 1];
    return interstitial;

}

- (void)interstitialDidDismissScreen:(GADInterstitial *)interstitial {
    self.interstitial = [self createAndLoadInterstitial];
}

// We've received an ad successfully.
- (void)adViewDidReceiveAd:(GADBannerView *)adView
{
    NSLog(@"Received ad successfully");
}

- (void)adView:(GADBannerView *)view didFailToReceiveAdWithError:(GADRequestError *)error
{
    NSLog(@"Failed to receive ad with error: %@", [error localizedFailureReason]);
}


-(void) onNicknameChanged:(UITextField *)textField
{
    if ([textField.text length] > 8)
    {
        textField.text = [textField.text substringToIndex:8];
        self->mNickNameChanged = false;
    }
    else
    {
        self->mNickNameChanged = true;
    }
}

- (void)onNicknameEntered:(UITextField *)textField
{
    [textField resignFirstResponder];
    if (self->mNickNameChanged == true)
    {
        NSString* str = textField.text;
        [msAengineInterface sendWideString: 5 : str];
        [msAengineInterface sendNickName: str : 0];
    }
}
-(void)onNicknameLeaved:(UITextField *)textField
{
    [textField resignFirstResponder];
    
    if (self->mNickNameChanged == true)
    {
        NSString* str = textField.text;
        [msAengineInterface sendWideString: 5 : str];
        [msAengineInterface sendNickName: str : 0];
    }
}

-(void) onTeamnameChanged:(UITextField *)textField
{
    if ([textField.text length] > 18)
    {
        textField.text = [textField.text substringToIndex:18];
    }
}

- (void)onTeamnameEntered:(UITextField *)textField
{
    [textField resignFirstResponder];
    NSString* str = textField.text;
    [msAengineInterface sendWideString: 29 : str];
}
-(void)onTeamnameLeaved:(UITextField *)textField
{
    [textField resignFirstResponder];
    NSString* str = textField.text;
    [msAengineInterface sendWideString: 29 : str];
}

- (BOOL)prefersStatusBarHidden {
    return YES;
}

- (void)dealloc
{
    [self tearDownGL];
    
    if ([EAGLContext currentContext] == self.context) {
        [EAGLContext setCurrentContext:nil];
    }
}

- (void)didReceiveMemoryWarning
{
    [super didReceiveMemoryWarning];
    
    if ([self isViewLoaded] && ([[self view] window] == nil)) {
        self.view = nil;
        
        [self tearDownGL];
        
        if ([EAGLContext currentContext] == self.context) {
            [EAGLContext setCurrentContext:nil];
        }
        self.context = nil;
    }
    
    // Dispose of any resources that can be recreated.
}



-(void)touchesBegan:(NSSet *)touches withEvent:(UIEvent *)event {
    
    
    for ( UITouch* touch in touches )
    {
        CGPoint location = [touch locationInView:[touch view]];
        
        int index = -1;
        for(int i = 0; i < 4; i++)
            if(mTouches[i] == nil)
            {
                index = i;
                mTouches[i] = touch;
                break;
            }
        
        if (index >= 0)
            [msAengineInterface updateInput:0:index:location.x:location.y];
        
    }
}

-(void)touchesEnded:(NSSet *)touches withEvent:(UIEvent *)event {
    
    for ( UITouch* touch in touches )
    {
        CGPoint location = [touch locationInView:[touch view]];
        
        int index = -1;
        for(int i = 0; i < 4; i++)
            if(mTouches[i] == touch)
            {
                index = i;
                mTouches[i] = nil;
                break;
            }
        
        if (index >= 0)
            [msAengineInterface updateInput:2:index:location.x:location.y];
        
    }
    
}

-(void)touchesCancelled:(NSSet *)touches withEvent:(UIEvent *)event {
    
    for ( UITouch* touch in touches )
    {
        CGPoint location = [touch locationInView:[touch view]];
        
        int index = -1;
        for(int i = 0; i < 4; i++)
            if(mTouches[i] == touch)
            {
                index = i;
                mTouches[i] = nil;
                break;
            }
        
        if (index >= 0)
            [msAengineInterface updateInput:2:index:location.x:location.y];
        
    }
    
}



-(void)touchesMoved:(NSSet *)touches withEvent:(UIEvent *)event {
    
    for ( UITouch* touch in touches )
    {
        
        CGPoint location = [touch locationInView:[touch view]];
        
        int index = -1;
        for(int i = 0; i < 4; i++)
            if(mTouches[i] == touch)
            {
                index = i;
                break;
            }
        
        if (index >= 0)
            [msAengineInterface updateInput:1:index:location.x:location.y];
        
    }
    
}



- (void)setupGL
{
    [EAGLContext setCurrentContext:self.context];
    
    CGRect screenBound = [[UIScreen mainScreen] bounds];
    CGSize screenSize = screenBound.size;
    int screenWidth = screenSize.width;
    int screenHeight = screenSize.height;
    
    NSLog(@"screen size : %i, %i", screenWidth, screenHeight);
    
    if (!mEngineInited)
    {
        mEngineInited = true;
        if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
        {
            [msAengineInterface initEngine:screenWidth:screenHeight];
        }
        else
        {
            [msAengineInterface initEngine:screenHeight:screenWidth];
        }
        
        
    }
    else
    {
        [msAengineInterface restoreSurface];
    }
    
    
    NSString* nick = textNickname.text;
    [msAengineInterface sendNickName: nick : 0];
    
    
    
}


- (void)tearDownGL
{
    [EAGLContext setCurrentContext:self.context];
}

- (void)postUpdate
{
    int statusdataready = [msAengineInterface getInt:64];
    int bannervis = [msAengineInterface getInt:46];
    int checkAchivement = [msAengineInterface getInt:16];
    int sharescore = [msAengineInterface getInt:19];
    
    if (sharescore != 0)
    {
        [msAengineInterface sendInt:19 : 0];
        
        [self sendScreenShot];
    }
    
    if (checkAchivement != 0)
    {
        [msAengineInterface sendInt:16:0];
        if (mSignedIn == true)
        {
            [self updateAchievements];
        }
        else
        {
            [self authenticateLocalPlayer];
        }
    }
    if (bannervis != 0)
    {
        [msAengineInterface sendInt:46 : 0];
        if (self.adBanner != nil && [msAengineInterface getInt:45] == 0)
        {
            if (bannervis == 1)
                self.adBanner.hidden = NO;
            else
                self.adBanner.hidden = YES;
        }
    }
    
    if (statusdataready != 0)
    {
        [msAengineInterface sendInt:64 : 0];
        
        if (mRoomClosed == false)
        {
            mMessageSendTryCount = 0;
            [self sendShootConfrimData];
        }
    }
    
}


- (void)update
{
    //menustatus or waitingnetworkstatus or loadingstatus
    int currentStatus = [msAengineInterface getInt:9];
    if (currentStatus == 6 || currentStatus == 10 || currentStatus == 9)
    {
        if (mSensorRegistered == true && mUsesSensors)
        {
            mSensorRegistered = false;
            [motionManager stopAccelerometerUpdates];
        }
        
        
 
        int nickNameVisReq = [msAengineInterface getInt:18];
        int teamNameVisReq = [msAengineInterface getInt:30];
        int nickNameChkReq = [msAengineInterface getInt:8];
        int gamecenterVisReq = [msAengineInterface getInt:6];
        int interstitialvis = [msAengineInterface getInt:47];
        //int singoperation = [msAengineInterface getInt:21];
        //int reqAutoMatch = [msAengineInterface getInt:60];
        int reqDisconnect = [msAengineInterface getInt:66];
        int reqInvite = [msAengineInterface getInt:67];
        //int reqHandleInvites = [msAengineInterface getInt:71];
        int pagelike = [msAengineInterface getInt:39];
        int watchvideo = [msAengineInterface getInt:40];
        int moreapps = [msAengineInterface getInt:53];
        
        int inappreq = [msAengineInterface getInt:42];
       
        int reqsave = [msAengineInterface getInt:86];
        int reqload = [msAengineInterface getInt:87];
        int reqRestorePurchases = [msAengineInterface getInt:100];
        

        
        if (reqRestorePurchases != 0)
        {
            [msAengineInterface sendInt:100 : 0];
           
            for (int i = 0; i < 6; i++) {
                if (mInAppController[i].mProductTaken)
                {
                    [mInAppController[i] restorePurchases];
                    break;
                }
                
            }
        }
        
        if (reqload != 0)
        {
            [msAengineInterface sendInt:87 : 0];
            
            [self loadGame];
        }
        
        if (reqsave != 0)
        {
            [msAengineInterface sendInt:86 : 0];
            
            [self saveGame];
        }
        
      
        
        if (interstitialvis != 0)
        {
            [msAengineInterface sendInt:47 : 0];
            if (self.interstitial != nil)
            {
                if (interstitialvis == 1)
                {
                    if ([self.interstitial isReady])
                    {
                        [self.interstitial presentFromRootViewController:self];
                    }
                }
                else if (interstitialvis == 2)
                {
                    if (mChartInited == true)
                    {
                        if ([Chartboost hasInterstitial:CBLocationHomeScreen])
                        {
                            [Chartboost showInterstitial:CBLocationHomeScreen];
                        }
                        [Chartboost cacheInterstitial:CBLocationHomeScreen];
                    }
                    
                }
                else if (interstitialvis == 3)
                {
                    // do nothing for admob.it will auto load
                    if (mChartInited == true)
                    {
                        [Chartboost cacheInterstitial:CBLocationHomeScreen];
                    }
                }
                
            }
        }
        
        
        if (moreapps != 0)
        {
            [msAengineInterface sendInt:53 : 0];
            
            if (mChartInited == true)
            {
                if ( [Chartboost hasMoreApps : CBLocationHomeScreen])
                {
                    [Chartboost showMoreApps:self location:CBLocationHomeScreen];
                    
                    [Chartboost cacheMoreApps:CBLocationHomeScreen];
                }
                else
                {
                    NSURL *url = [ [ NSURL alloc ] initWithString: @"https://itunes.apple.com/us/developer/digital-dash/id1087558294" ];
                    [[UIApplication sharedApplication] openURL:url];
                }
            }
            else
            {
                NSURL *url = [ [ NSURL alloc ] initWithString: @"https://itunes.apple.com/us/developer/digital-dash/id1087558294" ];
                [[UIApplication sharedApplication] openURL:url];
            }
        }
        
        if (watchvideo != 0)
        {
            [msAengineInterface sendInt:40 : 0];
            if (watchvideo == 1)
            {
                if (mChartInited == true)
                {
                    if ([Chartboost hasRewardedVideo:CBLocationHomeScreen])
                    {
                        [Chartboost showRewardedVideo:CBLocationHomeScreen];
                    }
                    [Chartboost cacheRewardedVideo:CBLocationHomeScreen];
                }
                
            }
        }
        
        
        if (teamNameVisReq != 0)
        {
            [msAengineInterface sendInt:30:0];
            if (teamNameVisReq == 1)
                textTeamname.hidden = NO;
            else
                textTeamname.hidden = YES;
        }
        
        if (nickNameVisReq != 0)
        {
            [msAengineInterface sendInt:18:0];
            if (nickNameVisReq == 1)
                textNickname.hidden = NO;
            else
                textNickname.hidden = YES;
        }
        
        if (nickNameChkReq != 0)
        {
            [msAengineInterface sendInt:8:0];
            NSString* nickText = [msAengineInterface getWideString:5];
            textNickname.text = nickText;
            [textNickname setNeedsDisplay];
            
            self->mNickNameChanged = true;
            [msAengineInterface sendNickName: nickText : 0];
        }
        
        if (pagelike != 0)
        {
            [msAengineInterface sendInt:39 : 0];
            
            if (pagelike == 1)
            {
                NSURL *url = [ [ NSURL alloc ] initWithString: @"https://www.facebook.com/digitaldashgames" ];
                [[UIApplication sharedApplication] openURL:url];
            }
            else if (pagelike == 2)
            {
                NSURL *url = [ [ NSURL alloc ] initWithString: @"https://mobile.twitter.com/digitaldashgame" ];
                [[UIApplication sharedApplication] openURL:url];
            }
            else if (pagelike == 3)
            {
                NSURL *url = [ [ NSURL alloc ] initWithString: @"https://www.youtube.com/channel/UCb1uYys1buateRJGsSck7Bw" ];
                [[UIApplication sharedApplication] openURL:url];
            }
            else if (pagelike == 4)
            {
                NSURL *url = [ [ NSURL alloc ] initWithString: @"https://itunes.apple.com/us/app/digital-soccer/id1153391617" ];
                [[UIApplication sharedApplication] openURL:url];
            }
            else if (pagelike == 5)
            {
                NSURL *url = [ [ NSURL alloc ] initWithString: @"https://itunes.apple.com/app/apple-store/id1176147574?mt=8" ];
                [[UIApplication sharedApplication] openURL:url];
            }
            
        }
        
        if (gamecenterVisReq != 0)
        {
            [msAengineInterface sendInt:6:0];
            if (mSignedIn == true)
            {
                if (gamecenterVisReq == 1)
                {
                    [self reportScores];
                    [self showLeaderboard];
                }
                else if (gamecenterVisReq == 2)
                {
                    [self updateAchievements];
                    [self showAchievements];
                }
            }
            else
            {
                [self authenticateLocalPlayer];
            }
        }
        
        


        if (reqInvite != 0)
        {
            [msAengineInterface sendInt:67:0];
            if (mSignedIn == true)
            {
                mRivalTextureSended = false;
                int minPlayers = 2;
                
                [self findAutoMatch: minPlayers];
            }
            else
            {
                [self authenticateLocalPlayer];
            }
        }

        
        if (reqDisconnect != 0)
        {
            [msAengineInterface sendInt:66:0];
            [self closeRoom];
        }
        
   
        
        if (inappreq != 0)
        {
            [msAengineInterface sendInt:42 : 0];
            if (inappreq == 1)
                [mInAppController[0] makePurchase: mInAppController[0]->mProduct];
            else if (inappreq == 2)
                [mInAppController[1] makePurchase: mInAppController[1]->mProduct];
            else if (inappreq == 3)
                [mInAppController[2] makePurchase: mInAppController[2]->mProduct];
            else if (inappreq == 4)
                [mInAppController[3] makePurchase: mInAppController[3]->mProduct];
            else if (inappreq == 5)
                [mInAppController[4] makePurchase: mInAppController[4]->mProduct];
            else if (inappreq == 6)
                [mInAppController[5] makePurchase: mInAppController[5]->mProduct];
        }
        
        // buy
        if (mInAppController[0].mSendBuyItemSignal == true)
        {
            mInAppController[0].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 125000];
        }
        if (mInAppController[1].mSendBuyItemSignal == true)
        {
            mInAppController[1].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 250000];
        }
        if (mInAppController[2].mSendBuyItemSignal == true)
        {
            mInAppController[2].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 500000];
        }
        if (mInAppController[3].mSendBuyItemSignal == true)
        {
            mInAppController[3].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 1250000];
        }
        if (mInAppController[4].mSendBuyItemSignal == true)
        {
            mInAppController[4].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 2500000];
        }
        if (mInAppController[5].mSendBuyItemSignal == true)
        {
            mInAppController[5].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 5000000];
        }
        
        // restore
        // if ! pro version
        if ([msAengineInterface getInt:45] == 0)
        {
            for (int i = 0; i < 6; i ++) {
                if (mInAppController[i].mSendRestoreSignal == true)
                {
                    mInAppController[i].mSendRestoreSignal = false;
                    [msAengineInterface sendInt:45: 1];
                    break;
                }
            }
        }
        
        
        
        
        
        if (mInAppController[0].mProductTaken)
        {
            // send market ready signal
            [msAengineInterface sendInt:32: 1];
        }
        
        
    }
    else
    {
        if (mSensorRegistered == false && mUsesSensors)
        {
            mSensorRegistered = true;
            [motionManager startAccelerometerUpdates];
        }
    }
    
    
    

    

    

    

    

    
     for (int i = 0; i < 6; i++)
     {
         
         if (mInAppController[i]->mProduct != nil && mInAppController[i].mSendBuyButtonEnableSignal == true && mInAppController[i].mPriceSended == false)
         {
             NSString *str = [NSString stringWithFormat:@"%@%@",mInAppController[i]->mProduct.price,[mInAppController[i]->mProduct.priceLocale objectForKey:NSLocaleCurrencyCode]];
             [msAengineInterface sendString:33 + i: str];
             mInAppController[i].mPriceSended = true;
             
             
         }
         
     }
    
    

    

    
    
    
}



- (void)glkView:(GLKView *)view drawInRect:(CGRect)rect
{
    if (mSensorRegistered == true)
    {
        mSensorX = motionManager.accelerometerData.acceleration.x;
        mSensorY = motionManager.accelerometerData.acceleration.y;
    
        UIDeviceOrientation ori = [[UIDevice currentDevice] orientation];
    
        if (ori == UIDeviceOrientationLandscapeLeft)
        {
            mOrientationFactor = -1.0f;
        }
        else if (ori == UIDeviceOrientationLandscapeRight)
        {
            mOrientationFactor = 1.0f;
        }
    
        [msAengineInterface updateInput:3:0:mSensorX * mOrientationFactor: mSensorY * mOrientationFactor];
    }
    
    [msAengineInterface stepEngine];
    
    [self postUpdate];
    
    
}


-(void)authenticateLocalPlayer
{
    if (mSignInOperationActive == false)
    {
        mSignInOperationActive = true;
        GKLocalPlayer *localPlayer = [GKLocalPlayer localPlayer];
    
        
        
        localPlayer.authenticateHandler = ^(UIViewController *viewController, NSError *error){
        if (viewController != nil)
        {
            [self presentViewController:viewController animated:YES completion:nil];
        }
        else
        {
            if ([GKLocalPlayer localPlayer].authenticated)
            {
                [[GKLocalPlayer localPlayer] registerListener:self];
                
                
                _mOwnerId = localPlayer.playerID;
                mSignedIn = true;
                [msAengineInterface sendInt:20: 1];
                
                NSLog(@"assign ettim id : %@", _mOwnerId);
                
                // Get the default leaderboard identifier.
                [[GKLocalPlayer localPlayer] loadDefaultLeaderboardIdentifierWithCompletionHandler:^(NSString *leaderboardIdentifier, NSError *error)
                {
                    
                    if (error != nil)
                    {
                        NSLog(@"%@", [error localizedDescription]);
                    }
                    else
                    {
                        _leaderboardIdentifier = leaderboardIdentifier;
                        
                        [self reportScores];
                    }
                }];
                
                [self retrieveSavedGames];
            }
            
            else
            {
                mSignedIn = false;
                [msAengineInterface sendInt:20: 0];
            }
        }
        };
        mSignInOperationActive = false;
    }
}

-(void)updateAchievements
{
    
    for (int i = 0; i < 20; i++)
    {
        int status = [msAengineInterface getAchivement:i];
        
        if (status == 1)
        {
            NSString* achievement_id = @"";
            
            if (i == 0)
                achievement_id = @"First_Goal";
            else if (i == 1)
                achievement_id = @"First_Strike";
            else if (i == 2)
                achievement_id = @"First_Multiplayer_Win";
            else if (i == 3)
                achievement_id = @"Reach_10_At_Survival_Mode";
            else if (i == 4)
                achievement_id = @"5_Goals_In_A_Row";
            else if (i == 5)
                achievement_id = @"Complete_Easy_Tournament";
            else if (i == 6)
                achievement_id = @"Score_Goal_Over_1500_Points";
            else if (i == 7)
                achievement_id = @"10_Multiplayer_Wins";
            else if (i == 8)
                achievement_id = @"Score_Goal_Over_Distance_30m";
            else if (i == 9)
                achievement_id = @"Reach_20_At_Survival_Mode";
            else if (i == 10)
                achievement_id = @"4_Strikes_In_A_Row";
            else if (i == 11)
                achievement_id = @"10_Goals_In_A_Row";
            else if (i == 12)
                achievement_id = @"Complete_Medium_Tournament";
            else if (i == 13)
                achievement_id = @"Reach_30_At_Survival_Mode";
            else if (i == 14)
                achievement_id = @"Score_Goal_Over_Distance_40m";
            else if (i == 15)
                achievement_id = @"25_Multiplayer_Wins";
            else if (i == 16)
                achievement_id = @"Score_20_Goals_In_A_Row";
            else if (i == 17)
                achievement_id = @"Score_Goal_Over_1700_Points";
            else if (i == 18)
                achievement_id = @"Score_8_Strikes_In_A_Row";
            else if (i == 19)
                achievement_id = @"Complete_Hard_Tournament";
            
            [self updateAchievement : achievement_id : i];
        }
    }
    
}

-(void)saveGame
{
    unsigned char* serializeddata = [msAengineInterface getNetwotkMsg:4];
    
    int totalgold = [msAengineInterface getInt:83];
    int totalskill = [msAengineInterface getInt:84];
    int len = [msAengineInterface getInt:85];
    
    NSData* pData = [NSData dataWithBytes: (const void *)serializeddata length: len];
    
    NSString *desc = [NSString stringWithFormat:@"Skill Count : %i - Gold : %i", totalskill, totalgold];
    
    GKLocalPlayer *localPlayer = [GKLocalPlayer localPlayer];
    [localPlayer saveGameData: pData
                     withName: desc
            completionHandler:^(GKSavedGame *savedGame, NSError *error)
            {
                if (error == nil)
                {
                    NSLog(@"Snapshot successfully saved");
                    [self retrieveSavedGames];
                }
                else
                {
                    NSLog(@"saveSnapshot error: %@", error.description);
                }
            }];
}

- (void)loadGame
{
    NSString* mySaveName = [msAengineInterface getString:88];
    GKLocalPlayer* localPlayer = [GKLocalPlayer localPlayer];
    if (!localPlayer.isAuthenticated)
    {
        return;
    }
    
    if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
    [ localPlayer fetchSavedGamesWithCompletionHandler:^( NSArray<GKSavedGame *> * savedGames ,NSError* error)
    {
        
        if(error != nil )
        {
            NSLog(@"Failed To find game Save %@" , error);
            return ;
        }
        
        
        int saveCount = (int)( (unsigned long) [savedGames count]);
        
        NSUInteger i= 0 ;
        
        NSUInteger foundIndex = -1 ;
        
        for( i = 0 ; i< saveCount ; i++ )
        {
            NSString *saveName = savedGames[i].name;
            
            NSLog(@" the save is : %@" , saveName ) ;
            
            if( [saveName isEqualToString:mySaveName])
            {
                
                foundIndex = i ;
            }
        }
        
        if( foundIndex != -1 )
        {
            [savedGames[foundIndex] loadDataWithCompletionHandler:^(NSData *data, NSError *error)
            {
                if(error != nil)
                {
                    NSLog(@"Failed To load game %@" , error);
                    return ;
                }
                
                NSUInteger size = [data length] / sizeof(unsigned char);
                unsigned char* array = (unsigned char*) [data bytes];
                
                [msAengineInterface sendNetwotkMsg: array : (int)size : @"savedgame"];
                
            }];
            
        }
        
        
    }];
}

-(void)retrieveSavedGames
{
    
    GKLocalPlayer* localPlayer = [GKLocalPlayer localPlayer];
    if (!localPlayer.isAuthenticated)
    {
        return;
    }
    
    if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
    [localPlayer fetchSavedGamesWithCompletionHandler:^( NSArray<GKSavedGame *> * savedGames ,NSError* error)
     {
         
         if(error != nil )
         {
             NSLog(@"Failed To find game Save %@" , error);
             return ;
         }
         
         
         int saveCount = (int)( (unsigned long) [savedGames count]);
         
         NSMutableArray<GKSavedGame *> * games = [NSMutableArray arrayWithArray:savedGames];
       
         
         NSLog(@"found game Save number is %d", saveCount);
         for( int i = 0 ; i< saveCount - 1; i++ )
         {
              for( int j = i + 1 ; j < saveCount ; j++ )
              {
                  if ([games[j].modificationDate compare:games[i].modificationDate] == NSOrderedDescending)
                  {
                      NSLog(@"date1 is later than date2");
                      GKSavedGame * temp = [games objectAtIndex:i];
                      [games replaceObjectAtIndex : i withObject:[games objectAtIndex:j]];
                      [games replaceObjectAtIndex : j withObject:temp];
                  }
              }
         }
         
         int max = saveCount;
         if (saveCount > 5) {
             max = 5;
         }
         
         for( int i = 0 ; i< max ; i++ )
         {
             NSString *saveName = games[i].name;
             NSDate *saveDate = games[i].modificationDate;
             NSDateFormatter *df = [[NSDateFormatter alloc] init]; //Will release itself for us
             [df setDateFormat:@"yyyy-MM-dd"];
             NSString* dateString = [df stringFromDate:saveDate]; //Simplified the code
             
             [msAengineInterface sendSavedGam : (int)i : dateString : saveName];
             
         }
         
         // delete more than 5
         for( int i = 5 ; i< saveCount ; i++ )
         {
             NSString *saveName = games[i].name;
             
             [localPlayer deleteSavedGamesWithName: saveName completionHandler : ^(NSError *error)
              {
                  if(error != nil)
                  {
                      NSLog(@"Failed To delete game %@" , error);
                      return ;
                  }
                                    
              }];

             
         }
         
     }];

}

-(void)reportScores
{
    
    int bestsurvival = [msAengineInterface getInt:73];
    if (bestsurvival > 0)
    {
        int64_t senddata = (int64_t)(bestsurvival);
        [self reportScore: @"Best_Survival_Score" : senddata];
    }
    
    int bestmultiplayer = [msAengineInterface getInt:74];
    if (bestmultiplayer > 0)
    {
        int64_t senddata = (int64_t)(bestmultiplayer);
        [self reportScore: @"Best_Multiplayer_Score" : senddata];
    }
    
    int totalscore = [msAengineInterface getInt:75];
    if (totalscore > 499)
    {
        int64_t senddata = (int64_t)(totalscore);
       [self reportScore: @"Total_Score" : senddata];
    }
    
    int goalsinarow = [msAengineInterface getInt:76];
    if (goalsinarow > 1)
    {
        int64_t senddata = (int64_t)(goalsinarow);
        [self reportScore: @"Goals_In_A_Row" : senddata];
    }
    
    int totalshots = [msAengineInterface getInt:77];
    if (totalshots > 0)
    {
        int64_t senddata = (int64_t)(totalshots);
        [self reportScore: @"Total_Shoots" : senddata];
    }

}

-(void)reportScore : (NSString*) leaderBoardId : (int64_t) scoreP
{
    // Create a GKScore object to assign the score and report it as a NSArray object.
    GKScore *score = [[GKScore alloc] initWithLeaderboardIdentifier:leaderBoardId];
    score.value = scoreP;
    
    [GKScore reportScores:@[score] withCompletionHandler:^(NSError *error)
    {
        if (error != nil)
        {
            NSLog(@"%@", [error localizedDescription]);
        }
    }];
}




-(void)showLeaderboard
{
    GKGameCenterViewController *gcViewController = [[GKGameCenterViewController alloc] init];
    
    gcViewController.gameCenterDelegate = self;
    
    
    gcViewController.viewState = GKGameCenterViewControllerStateLeaderboards;
    //gcViewController.leaderboardIdentifier = _leaderboardIdentifier;
    
    
    [self presentViewController:gcViewController animated:YES completion:nil];
}


-(void)gameCenterViewControllerDidFinish:(GKGameCenterViewController *)gameCenterViewController
{
    [gameCenterViewController dismissViewControllerAnimated:YES completion:nil];
}

-(void)showAchievements
{
    GKGameCenterViewController *gcViewController = [[GKGameCenterViewController alloc] init];
    
    gcViewController.gameCenterDelegate = self;
    
    gcViewController.viewState = GKGameCenterViewControllerStateAchievements;
    
    [self presentViewController:gcViewController animated:YES completion:nil];
}

-(void)updateAchievement : (NSString*) achievementId : (int) index
{

    GKAchievement *scoreAchievement = [[GKAchievement alloc] initWithIdentifier:achievementId];
    scoreAchievement.percentComplete = 100;
    
    
    NSArray *achievements =  @[scoreAchievement];
    
    [GKAchievement reportAchievements:achievements withCompletionHandler:^(NSError *error)
     {
        if (error != nil)
        {
            NSLog(@"%@", [error localizedDescription]);
        }
        else
        {
            [msAengineInterface sendAchivement:index:2];
            
        }
    }];
}

-(void)findAutoMatch : (int)numPlayers
{
    if (mRoomClosed == false || mSignedIn == false) return;
    
    mMatchStarted = false;
    
    self.match = nil;
    [self dismissViewControllerAnimated:NO completion:nil];
    
    GKMatchRequest *request = [[GKMatchRequest alloc] init];
    request.minPlayers = numPlayers;
    request.maxPlayers = numPlayers;
    
    GKMatchmakerViewController *mmvc =
    [[GKMatchmakerViewController alloc] initWithMatchRequest:request];
    mmvc.matchmakerDelegate = self;
    
    [self presentViewController:mmvc animated:YES completion:nil];
}

// The user has cancelled matchmaking
- (void)matchmakerViewControllerWasCancelled:(GKMatchmakerViewController *)viewController {
    [viewController dismissViewControllerAnimated:YES completion:nil];
    [msAengineInterface sendInt: 62 : 1];
    [self closeRoom];
}

// Matchmaking has failed with an error
- (void)matchmakerViewController:(GKMatchmakerViewController *)viewController didFailWithError:(NSError *)error {
    [viewController dismissViewControllerAnimated:YES completion:nil];
    NSLog(@"Error finding match: %@", error.localizedDescription);
    [msAengineInterface sendInt: 62 : 1];
    [self closeRoom];
}

// A peer-to-peer match has been found, the game should start
- (void)matchmakerViewController:(GKMatchmakerViewController *)viewController didFindMatch:(GKMatch *)match {
    [viewController dismissViewControllerAnimated:YES completion:nil];
    self.match = match;
    match.delegate = self;
    
    // once buraya geldini varsayiyorum. onroomcreated gibi
    [msAengineInterface sendString:61: _mOwnerId];
    mRoomClosed = false;
    
    if (match.expectedPlayerCount == 0 && mMatchStarted == false)
    {
        mMatchStarted = true;
        
        [self retreivePlayerInfos];
        
        mMessageSendTryCount = 0;
        [self sendNetworkInitInfo];
        
    }
}

// The match received data sent from the player.
- (void)match:(GKMatch *)match didReceiveData:(NSData *)data fromPlayer:(NSString *)playerID {
    if (_match != match) return;
    
    int len = (int)data.length;
    unsigned char* pdata = (unsigned char*)[data bytes];
    
    [msAengineInterface sendNetwotkMsg:pdata :len :playerID];
    
    if (mRivalTextureSended ==false)
    {
        mRivalTextureSended = true;
        
        mMessageSendTryCount = 0;
        [self sendNetworkInitInfo];
        
        NSString* rivalNick = [msAengineInterface getWideString:82];
        
        [msAengineInterface sendNickName: rivalNick : 1];

    }
    
}

// The player state changed (eg. connected or disconnected)
- (void)match:(GKMatch *)match player:(NSString *)playerID didChangeState:(GKPlayerConnectionState)state {
    if (_match != match) return;
    
   
    
    switch (state)
    {
        case GKPlayerStateConnected:
            // handle a new player connection.
            NSLog(@"Player connected!");
        
        
            if (match.expectedPlayerCount == 0 && mMatchStarted == false)
            {
                mMatchStarted = true;
                NSLog(@"Ready to start match!");
                
                [self retreivePlayerInfos];
                mMessageSendTryCount = 0;
                [self sendNetworkInitInfo];
            }
            
            break;
        
        case GKPlayerStateDisconnected:
            // a player just disconnected.
            NSLog(@"Player disconnected!");
            if (mRoomClosed == false)
            {
                [msAengineInterface sendInt: 72 : 1];
                [self closeRoom];
            }
        
            break;
    }
}

// The match was unable to connect with the player due to an error.
- (void)match:(GKMatch *)match connectionWithPlayerFailed:(NSString *)playerID withError:(NSError *)error {
    
    if (_match != match) return;
    
    NSLog(@"Failed to connect to player with error: %@", error.localizedDescription);
    [msAengineInterface sendInt: 62 : 1];
    [self closeRoom];
}

// The match was unable to be established with any players due to an error.
- (void)match:(GKMatch *)match didFailWithError:(NSError *)error {
    
    if (_match != match) return;
    
    NSLog(@"Match failed with error: %@", error.localizedDescription);
    [msAengineInterface sendInt: 62 : 1];
    [self closeRoom];
}

-(void)closeRoom
{
    if (mRoomClosed == false)
    {
        mRoomClosed = true;
        [_match disconnect];
    }
}


-(void)sendShootConfrimData
{
    unsigned char* msg = [msAengineInterface getNetwotkMsg:3];
    int len = [msAengineInterface getInt:90];
    
    NSData *packet = [NSData dataWithBytes: (const void *)msg length: len];
    
    
    NSError *error;
    [_match sendDataToAllPlayers: packet withDataMode: GKMatchSendDataReliable error: &error];
    if (error != nil)
    {
        // handle the error
        // try to send 20 times
        mMessageSendTryCount ++;
        if (mMessageSendTryCount < 20)
        {
            [self sendShootConfrimData];
        }
    }
    
}

-(void)sendNetworkInitInfo
{
    unsigned  char* msg = [msAengineInterface getNetwotkMsg:2];
    int len = [msAengineInterface getInt:89];
    
    NSData *packet = [NSData dataWithBytes: (const void *)msg length: len];
    
    NSError *error;
    [_match sendDataToAllPlayers: packet withDataMode: GKMatchSendDataReliable error: &error];
    if (error != nil)
    {
        // handle the error
        // try to send 20 times
        mMessageSendTryCount ++;
        if (mMessageSendTryCount < 20)
        {
            [self sendNetworkInitInfo];
        }
    }
    
}


-(void)player:(GKPlayer *)player didAcceptInvite:(GKInvite *)invite
{
    mMatchStarted = false;
    mRivalTextureSended = false;
    [msAengineInterface sendInt: 69 : 1];
    
    GKMatchmakerViewController *mmvc =
    [[GKMatchmakerViewController alloc] initWithInvite:invite];
    mmvc.matchmakerDelegate = self;
    
    [self presentViewController:mmvc animated:YES completion:nil];
    
}


-(void)player:(GKPlayer *)player didRequestMatchWithPlayers:(NSArray *)playerIDsToInvite
{
   /* mMatchStarted = false;
    //......insert some cleanup code for managing view controllers
    GKMatchRequest *match = [[GKMatchRequest alloc]init];
    match.playersToInvite = playerIDsToInvite;
    
    GKMatchmakerViewController *mmvc = [[GKMatchmakerViewController alloc]initWithMatchRequest:match];
    mmvc.matchmakerDelegate = self;
    [[[[[UIApplication sharedApplication]delegate]window]rootViewController]presentViewController:mmvc animated:YES completion:nil];*/
}

-(void)retreivePlayerInfos
{
    
        
    GKLocalPlayer *localPlayer = [GKLocalPlayer localPlayer];
    [localPlayer loadPhotoForSize:GKPhotoSizeSmall withCompletionHandler:^(UIImage *photo, NSError *error)
     {
         if (error != nil)
         {
             NSLog(@"%@", error.localizedDescription);
             [msAengineInterface sendPlayerInfo: NULL : 0 : localPlayer.playerID : localPlayer.alias];
         }
         else
         {
             if (photo != nil)
             {
                 UIGraphicsBeginImageContext(photo.size);
                 [photo drawInRect:CGRectMake(0,0,photo.size.width,photo.size.height)];
                 
                 UIImage *newImage = UIGraphicsGetImageFromCurrentImageContext();
                 UIGraphicsEndImageContext();
                 
                 NSData *imageData = UIImageJPEGRepresentation(newImage, 0.5f);
                 int len = (int)[imageData length];
                 char *byteData= (char*)malloc(len);
                 [imageData  getBytes:byteData length:len];
                 
                 [msAengineInterface sendPlayerInfo: byteData : len : localPlayer.playerID : localPlayer.alias]; //isit alias
             }
             else
             {
                 [msAengineInterface sendPlayerInfo: NULL : 0 : localPlayer.playerID : localPlayer.alias];
             }
         }
         
         
         
     }];

    NSLog(@"id sayisi %i", (int)_match.playerIDs.count);

     
    [GKPlayer loadPlayersForIdentifiers:_match.playerIDs
                  withCompletionHandler:^(NSArray *players, NSError *error)
     {
  
         if ( players != nil && error == nil)
         {
              NSLog(@"donen player sayisi %i", (int)players.count);
             
             for (GKPlayer* player in players)
             {
                 if (player != nil)
                 {
                 NSLog(@"bu da player adi %@", player.alias);
                 
                 [player loadPhotoForSize:GKPhotoSizeSmall withCompletionHandler:^(UIImage *photo, NSError *error)
                  {
                      if (error != nil)
                      {
                          NSLog(@"%@", error.localizedDescription);
                          [msAengineInterface sendPlayerInfo: NULL : 0 : player.playerID : player.alias];
                      }
                      else
                      {
                          if (photo != nil)
                          {
                              UIGraphicsBeginImageContext(photo.size);
                              [photo drawInRect:CGRectMake(0,0,photo.size.width,photo.size.height)];
                              
                              UIImage *newImage = UIGraphicsGetImageFromCurrentImageContext();
                              UIGraphicsEndImageContext();
                              
                              NSData *imageData = UIImageJPEGRepresentation(newImage, 0.5f);
                              int len = (int)[imageData length];
                              char *byteData= (char*)malloc(len);
                              [imageData  getBytes:byteData length:len];
                              
                              [msAengineInterface sendPlayerInfo: byteData : len : player.playerID : player.alias]; //isit alias
                          }
                          else
                          {
                              [msAengineInterface sendPlayerInfo: NULL : 0 : player.playerID : player.alias];
                          }
                      }
                      
                      
                      
                  }];
                 }
                 
             }
             
         }
         
         
     }];

    
 
   
}

-(void)sendScreenShot
{
    //NSString *urlstr = @"https://itunes.apple.com/us/app/digital-soccer/id1153391617";
    
    
    //NSURL *url = [NSURL URLWithString:urlstr];
    
    UIImage *finalImage = [self drawGlToImage];
    
    NSString *str = @"#DigitalSoccer : https://itunes.apple.com/us/app/digital-soccer/id1153391617 ";
    
    
    NSMutableArray *dataToShare = [NSMutableArray new];
    
    [dataToShare addObject:finalImage];
    
    [dataToShare addObject:str];
    
    //[dataToShare addObject:url];
    
    UIActivityViewController* activityViewController =
    [[UIActivityViewController alloc] initWithActivityItems:dataToShare
                                          applicationActivities:nil];
    
    NSArray *excludedActivities = @[UIActivityTypePrint,
                                    UIActivityTypeCopyToPasteboard,
                                    UIActivityTypeAssignToContact,
                                    UIActivityTypeSaveToCameraRoll,
                                    UIActivityTypeAddToReadingList,
                                    ];
    
    activityViewController.excludedActivityTypes = excludedActivities;
        
    if ( [activityViewController respondsToSelector:@selector(popoverPresentationController)] )
    {
        // iOS8
        activityViewController.popoverPresentationController.sourceView = self.view;
    }
        
    [activityViewController setCompletionWithItemsHandler:^(NSString *activityType, BOOL completed, NSArray *returnedItems, NSError *activityError) {
        
        
            [msAengineInterface resumeGame];
        
     }];
        
     [self presentViewController:activityViewController animated:YES completion:^{  }];
  
}

- (UIImage *)drawGlToImage
{
    UIScreen *mainScreen = [UIScreen mainScreen];
    
    float den = [mainScreen scale];
    if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
        den = [mainScreen nativeScale];

    
    int s = den;
    
    
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    
    
    int width = viewport[2];
    int height = viewport[3];
    
    int myDataLength = width * height * 4;
    GLubyte *buffer = (GLubyte *) malloc(myDataLength);
    GLubyte *buffer2 = (GLubyte *) malloc(myDataLength);
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, buffer);
    for(int y1 = 0; y1 < height; y1++) {
        for(int x1 = 0; x1 <width * 4; x1++) {
            buffer2[(height - 1 - y1) * width * 4 + x1] = buffer[y1 * 4 * width + x1];
        }
    }
    free(buffer);
    
    CGDataProviderRef provider = CGDataProviderCreateWithData(NULL, buffer2, myDataLength, NULL);
    int bitsPerComponent = 8;
    int bitsPerPixel = 32;
    int bytesPerRow = 4 * width;
    CGColorSpaceRef colorSpaceRef = CGColorSpaceCreateDeviceRGB();
    CGBitmapInfo bitmapInfo = kCGBitmapByteOrderDefault;
    CGColorRenderingIntent renderingIntent = kCGRenderingIntentDefault;
    CGImageRef imageRef = CGImageCreate(width, height, bitsPerComponent, bitsPerPixel, bytesPerRow, colorSpaceRef, bitmapInfo, provider, NULL, NO, renderingIntent);
    CGColorSpaceRelease(colorSpaceRef);
    CGDataProviderRelease(provider);
    UIImage *image = [ UIImage imageWithCGImage:imageRef scale:s orientation:UIImageOrientationUp ];
    return image;
}


@end
