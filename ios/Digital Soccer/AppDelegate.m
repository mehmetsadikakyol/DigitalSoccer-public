//
//  AppDelegate.m
//  Racing Garage
//
//  Created by Digital Dash on 2.06.2016.
//  Copyright © 2016 Digital Dash. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "AppDelegate.h"
#import "GameViewController.h"
#import <CommonCrypto/CommonDigest.h>
#import <AdSupport/AdSupport.h>
#import "msAengineInterface.h"

@interface AppDelegate ()

@end

@implementation AppDelegate


- (BOOL)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)launchOptions {
    // Override point for customization after application launch.

    [[UIApplication sharedApplication] setIdleTimerDisabled:YES];

    return YES;
}


- (void)applicationWillResignActive:(UIApplication *)application {
    // Sent when the application is about to move from active to inactive state. This can occur for certain types of temporary interruptions (such as an incoming phone call or SMS message) or when the user quits the application and it begins the transition to the background state.
    // Use this method to pause ongoing tasks, disable timers, and throttle down OpenGL ES frame rates. Games should use this method to pause the game.
}

- (void)applicationDidEnterBackground:(UIApplication *)application {
    // Use this method to release shared resources, save user data, invalidate timers, and store enough application state information to restore your application to its current state in case it is terminated later.
    // If your application supports background execution, this method is called instead of applicationWillTerminate: when the user quits.
    
    self.mLastCheckTime = [[NSDate date] timeIntervalSince1970];
    [msAengineInterface pauseGame];
}

- (void)applicationWillEnterForeground:(UIApplication *)application {
    // Called as part of the transition from the background to the inactive state; here you can undo many of the changes made on entering the background.
}

- (void)applicationDidBecomeActive:(UIApplication *)application {
    // Restart any tasks that were paused (or not yet started) while the application was inactive. If the application was previously in the background, optionally refresh the user interface.
    int deltaTime =  [[NSDate date] timeIntervalSince1970] - self.mLastCheckTime ;
    
    [msAengineInterface sendInt:54 :deltaTime];
    
    NSDate *localDate = [NSDate date];
    
    NSDateFormatter *timeFormatter = [[NSDateFormatter alloc]init];
    timeFormatter.dateFormat = @"HH:mm:ss";
    
    
    NSString *timeString = [timeFormatter stringFromDate: localDate];
    
    [msAengineInterface sendString:4 :timeString];
   
    
    GameViewController *vc = (GameViewController*)self.window.rootViewController;
    
    if (vc != nil)
    {
        int deltaTimetoUpdate =  [[NSDate date] timeIntervalSince1970] - vc->mLastScoreCheckTime;
        
        if (deltaTimetoUpdate > 60 * 15 ) // 15 minutes
        {
            [vc doInternetProcess];
        }
        
    }

    [msAengineInterface resumeGame];
}

- (void)applicationWillTerminate:(UIApplication *)application {
    // Called when the application is about to terminate. Save data if appropriate. See also applicationDidEnterBackground:.
}

@end
