//
//  GameViewController.h
//  Racing Garage
//
//  Created by Digital Dash on 2.06.2016.
//  Copyright © 2016 Digital Dash. All rights reserved.
//


#import <UIKit/UIKit.h>
#import <GLKit/GLKit.h>
#import <CoreMotion/CoreMotion.h>
#import "InAppPurchaseController.h"
#import "GADBannerViewDelegate.h"
#import "GADBannerView.h"
#import "GADRequest.h"
#import "ScoreRefresher.h"
#import <GameKit/GameKit.h>

@class GADBannerView, GADRequest;


@interface GameViewController : GLKViewController <GADBannerViewDelegate, GKGameCenterControllerDelegate, GKMatchmakerViewControllerDelegate, GKMatchDelegate, GKLocalPlayerListener>
{
    
    UITextField* textNickname;
    
    UITextField* textTeamname;
    
    CMMotionManager *motionManager;
    
    float mSensorX;
    
    float mSensorY;
    
    float mOrientationFactor;
    
    bool mUsesSensors;
    
    bool mNickNameChanged;
    
    bool mEngineInited;
    
    bool mSensorRegistered;
    
    bool mSignedIn;
    
    bool mRoomClosed;
    
    bool mMatchStarted;
    
    bool mRivalTextureSended;
    
    int mMessageSendTryCount;
    
    bool mSignInOperationActive;
    
   
    
    UITouch* mTouches[4];
    
    InAppPurchaseController* mInAppController[6];
    
    GADBannerView *bannerView_;
    
    @public
    double mLastScoreCheckTime;
    
}


@property UIView *mView;

@property (nonatomic, retain) GADBannerView *adBanner;

@property (nonatomic, strong) GKMatch *match;

@property ScoreRefresher *mScoreRefresher;

- (void) doInternetProcess;

@end
