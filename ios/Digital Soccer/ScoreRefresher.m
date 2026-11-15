//
//  ScoreRefresher.m
//  Digital Soccer
//
//  Created by Raster Studios on 08.11.2016.
//  Copyright (c) 2016 Digital Dash. All rights reserved.
//

#import "ScoreRefresher.h"
#import "msAengineInterface.h"


@implementation ScoreRefresher

- (id)init
{
    self = [super init];
    
    return self;
    
}

- (void) execute
{
    [self getDate];
    
    bool send = [self getTodaysBestScores];
    
    if (send)
    {
        [self sendPlayerBestGoal : 1];
        [self getTodaysBestScores];
    }
    
    send = [self getWorldBestScores];
    
    if (send)
    {
        [self sendPlayerBestGoal : 0];
    	[self getWorldBestScores];
    }
    
    
 

    [msAengineInterface saveHiScores];

}

- (void) getDate
{
	@try
    {
        NSURL *url = [NSURL URLWithString:@"https://www.digitaldashgames.com/services/digitalsoccer/getdate.php"];
        
        
        NSMutableURLRequest *request = [[NSMutableURLRequest alloc] init];
        [request setURL:url];
        [request setTimeoutInterval:240];
		
        NSURLResponse *response = [NSURLResponse alloc];
        NSError* error = nil;
        NSData *data = [NSURLConnection sendSynchronousRequest:request returningResponse:&response error:&error];
      
        bool datetaken = false;
        if (error != nil)
        {
            NSLog(@"Exception: %@", error);
        }
        
        else if (data != nil)
        {
            NSString *resCurrent = [[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding];
                 
            mYear = [[[resCurrent substringFromIndex:7] substringToIndex:4] intValue];
            mMonth = [[[resCurrent substringFromIndex:4] substringToIndex:2] intValue];
            mDay = [[[resCurrent substringFromIndex:1] substringToIndex:2] intValue];
            
           
            if (mYear >= 2016)
            {
                datetaken = true;
                NSString* dateString = [[resCurrent substringFromIndex:1] substringToIndex:10];
                
                [msAengineInterface sendString:17 : dateString];
            }
        }
        
        if (datetaken == false)
        {
            NSDate *today = [NSDate date];
            NSDateFormatter *dateFormat = [[NSDateFormatter alloc] init];
            [dateFormat setDateFormat:@"dd/MM/yyyy"];
            NSString *dateString = [dateFormat stringFromDate:today];
            NSLog(@"date: %@", dateString);
            
            [msAengineInterface sendString:17 :dateString];
        }
      
    }
    @catch (NSException * e)
    {
        NSLog(@"Exception: %@", e);
        
        NSDate *today = [NSDate date];
        NSDateFormatter *dateFormat = [[NSDateFormatter alloc] init];
        [dateFormat setDateFormat:@"dd/MM/yyyy"];
        NSString *dateString = [dateFormat stringFromDate:today];
        NSLog(@"date: %@", dateString);
        
        [msAengineInterface sendString:17 :dateString];
        return;
    }
}

- (bool) getTodaysBestScores
{
    bool sendplayerdata = false;
    bool playerdataalsoinlist = false;
    int playerBestGoal = [msAengineInterface getInt:12];
    NSString* playerdeviceid = [msAengineInterface getString:1];
    
    
    @try {
    
        NSDictionary *jsonDictionary = [NSDictionary dictionaryWithObjectsAndKeys:
                                    @"localhost", @"HOST",
                                    @"gitaldas_admin", @"USER",
                                    @"msA164301;", @"PASS",
                                    @"gitaldas_digitalsoccer", @"DB",
                                    [NSString stringWithFormat:@"%i", mYear], @"YEAR",
                                    [NSString stringWithFormat:@"%i", mMonth], @"MONTH",
                                    [NSString stringWithFormat:@"%i", mDay], @"DAY",
                                    nil];
    
    NSError* error = nil;
    NSData* jsonData = [NSJSONSerialization dataWithJSONObject:jsonDictionary options:kNilOptions error:&error];
    
    NSURL *url = [NSURL URLWithString:@"https://www.digitaldashgames.com/services/digitalsoccer/gettodaysbestgoalsext.php"];
    
    NSMutableURLRequest *request = [[NSMutableURLRequest alloc] init];
    [request setURL:url];
    [request setTimeoutInterval:240];
    [request setHTTPMethod:@"POST"];
    [request setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
    [request setValue:@"application/json" forHTTPHeaderField:@"Accept"];
    [request setHTTPBody:jsonData];
    
    NSURLResponse *response = [NSURLResponse alloc];
    error = nil;
    NSData *data = [NSURLConnection sendSynchronousRequest:request returningResponse:&response error:&error];
    
    
    if (error != nil)
    {
        NSLog(@"Exception: %@", error);
        return false;
    }
    
    if (data != nil)
    {
        NSDictionary* json = [NSJSONSerialization JSONObjectWithData:data
                                                             options:kNilOptions
                                                               error:nil];
        NSArray *items = [json objectForKey:@"posts"];
        
        
        int i = 0;
        for (NSDictionary *item in items )
        {
            
            if (item != nil)
            {
               
                int ids = [[item objectForKey:@"ID"] intValue];
                int score = [[item objectForKey:@"SCORE"] intValue];
                NSString* nickname = [item objectForKey:@"NICKNAME"];
                NSString* country = [item objectForKey:@"COUNTRY"];
                NSString* deviceid = [item objectForKey:@"DEVICEID"];
                NSString* replaydataencoded64 = [item objectForKey:@"REPLAYDATA"];
                int year = [[item objectForKey:@"YEAR"] intValue];
                int month = [[item objectForKey:@"MONTH"] intValue];
                int day = [[item objectForKey:@"DAY"] intValue];
                int replaydatasize = [[item objectForKey:@"REPLAYDATASIZE"] intValue];
                
                NSData *replayData = [[NSData alloc] initWithBase64EncodedString:replaydataencoded64 options:0];
               
                unsigned char* array = (unsigned char*) [replayData bytes];

              
                [msAengineInterface sendHiScores:50 + i :ids :score :nickname :country :deviceid :year :month :day :array :replaydatasize];
                
                if (score == playerBestGoal)
                {
                    if ([deviceid isEqualToString:playerdeviceid])
                    {
                        playerdataalsoinlist = true;
                    }
                }
                
                if (!playerdataalsoinlist && score < playerBestGoal && playerBestGoal > 0)
                {
                    sendplayerdata = true;
                }
            }
            
          
            
            
            i ++;
            
        }
        if (!playerdataalsoinlist && items.count < 5 && playerBestGoal > 0)
        {
            sendplayerdata = true;
        }
        
        if ((int)items.count == 0)
            return sendplayerdata;
        
        for (int i = (int)items.count; i < 5; i++)
        {
            unsigned char* array = nil;
            [msAengineInterface sendHiScores:50 + i :0 :0 : @"Player" : @"US" : @"Empty" : 2017 : 1 : 1 : array : 0];
        
        }
    }
    }
    @catch (NSException * e)
    {
        NSLog(@"Exception: %@", e);
    }
    
    return sendplayerdata;
}

- (bool) getWorldBestScores
{

    
    bool sendplayerdata = false;
    bool playerdataalsoinlist = false;
    int playerBestGoal = [msAengineInterface getInt:11];
    NSString* playerdeviceid = [msAengineInterface getString:1];
    
    @try {
   
    NSDictionary *jsonDictionary = [NSDictionary dictionaryWithObjectsAndKeys:
                                    @"localhost", @"HOST",
                                    @"gitaldas_admin", @"USER",
                                    @"msA164301;", @"PASS",
                                    @"gitaldas_digitalsoccer", @"DB",
                                    nil];
    
    NSError* error = nil;
    NSData* jsonData = [NSJSONSerialization dataWithJSONObject:jsonDictionary options:kNilOptions error:&error];
    
    NSURL *url = [NSURL URLWithString:@"https://www.digitaldashgames.com/services/digitalsoccer/getworldbestgoalsext.php"];
    
    NSMutableURLRequest *request = [[NSMutableURLRequest alloc] init];
    [request setURL:url];
    [request setTimeoutInterval:240];
    [request setHTTPMethod:@"POST"];
    [request setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
    [request setValue:@"application/json" forHTTPHeaderField:@"Accept"];
    [request setHTTPBody:jsonData];
    
    NSURLResponse *response = [NSURLResponse alloc];
    error = nil;
    NSData *data = [NSURLConnection sendSynchronousRequest:request returningResponse:&response error:&error];
    
    
    if (error != nil)
    {
        NSLog(@"Exception: %@", error);
        return false;
    }
    
    if (data != nil)
    {
        NSDictionary* json = [NSJSONSerialization JSONObjectWithData:data
                                                             options:kNilOptions
                                                               error:nil];
        NSArray *items = [json objectForKey:@"posts"];
        
        
        int i = 0;
        for (NSDictionary *item in items )
        {
            
            if (item != nil)
            {
                int ids = [[item objectForKey:@"ID"] intValue];
                int score = [[item objectForKey:@"SCORE"] intValue];
                NSString* nickname = [item objectForKey:@"NICKNAME"];
                NSString* country = [item objectForKey:@"COUNTRY"];
                NSString* deviceid = [item objectForKey:@"DEVICEID"];
                NSString* replaydataencoded64 = [item objectForKey:@"REPLAYDATA"];
                int year = [[item objectForKey:@"YEAR"] intValue];
                int month = [[item objectForKey:@"MONTH"] intValue];
                int day = [[item objectForKey:@"DAY"] intValue];
                int replaydatasize = [[item objectForKey:@"REPLAYDATASIZE"] intValue];
                
                NSData *replayData = [[NSData alloc] initWithBase64EncodedString:replaydataencoded64 options:0];
                
                unsigned char* array = (unsigned char*) [replayData bytes];
                
                
                [msAengineInterface sendHiScores: i :ids :score :nickname :country :deviceid :year :month :day :array :replaydatasize];
   
                
                if (score == playerBestGoal)
                {
                    if ([deviceid isEqualToString:playerdeviceid])
                    {
                        playerdataalsoinlist = true;
                    }
                }
                
                
                if (!playerdataalsoinlist && score < playerBestGoal && playerBestGoal > 0)
                {
                    sendplayerdata = true;
                }
            }
            i ++;
            
        }
        if (!playerdataalsoinlist && items.count < 50 && playerBestGoal > 0)
        {
            sendplayerdata = true;
        }
        
        if ((int)items.count == 0)
            return false;
        
        for (int i = (int)items.count; i < 50; i++)
        {
            unsigned char* array = nil;
            [msAengineInterface sendHiScores:i :0 :0 : @"Player" : @"US" : @"Empty" : 2017 : 1 : 1 : array : 0];
            
        }
    }
    }
    @catch (NSException * e)
    {
        NSLog(@"Exception: %@", e);
    }
    return sendplayerdata;
    
}

- (void) sendPlayerBestGoal : (int) index
{
    NSString* nickname = [msAengineInterface getWideString:13 + index * 2];
    NSString* country = [msAengineInterface getString:14 + index * 8];
    
    int playerBestGoal = [msAengineInterface getInt :11 + index];
    
    /////// 1.4.8 patch ////////////////////////
    // dont send todays best goal unless it would make the player's own top 10 best goals list
    if (index == 1)
    {
        int playerTop10Score = [msAengineInterface getInt :57]; // player's 10th (lowest) best goal score

        if (playerBestGoal < playerTop10Score)
            return;

        // dont re-upload a goal we already successfully sent today - getTodaysBestScores' "is my
        // score already in the server's list" check races the server's own write-then-read
        // consistency (a relaunch can query the list again before the previous upload is visible
        // in it), which was flooding the today's-best-goals list with duplicates of this player's
        // own goal. This is a durable local record of the last goal we actually sent, so a relaunch
        // never resends the same one regardless of what the server's list currently shows.
        NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
        if ([defaults integerForKey:@"TodaysBestGoalSentScore"] == playerBestGoal &&
            [defaults integerForKey:@"TodaysBestGoalSentYear"] == mYear &&
            [defaults integerForKey:@"TodaysBestGoalSentMonth"] == mMonth &&
            [defaults integerForKey:@"TodaysBestGoalSentDay"] == mDay)
            return;
    }
    //////////////////////////////////////////////////////////
    
    NSString* playerdeviceid = [msAengineInterface getString:1];
    
    int year = [msAengineInterface getInt :23 + index * 3];
    int month = [msAengineInterface getInt :24 + index * 3];
    int day = [msAengineInterface getInt :25 + index * 3];
    
    @try {
   
    unsigned char* replaydata = [msAengineInterface getBestGoalRepData:index];

    int len = [msAengineInterface getInt :91 + index];
    NSData *encodeData = [NSData dataWithBytes: (const void *)replaydata length: len];
    
    NSString *replaydataBase64 = [encodeData base64EncodedStringWithOptions:0];
 
    
    NSDictionary *jsonDictionary = [NSDictionary dictionaryWithObjectsAndKeys:
                                    nickname, @"NICKNAME",
                                    [NSString stringWithFormat:@"%i", playerBestGoal], @"SCORE",
                                    country, @"COUNTRY",
                                    playerdeviceid, @"DEVICEID",
                                    [NSString stringWithFormat:@"%i", year], @"YEAR",
                                    [NSString stringWithFormat:@"%i", month], @"MONTH",
                                    [NSString stringWithFormat:@"%i", day], @"DAY",
                                    replaydataBase64, @"REPLAYDATA",
                                    [NSString stringWithFormat:@"%i", len], @"REPLAYDATASIZE",
                                    @"localhost", @"HOST",
                                    @"gitaldas_admin", @"USER",
                                    @"msA164301;", @"PASS",
                                    @"gitaldas_digitalsoccer", @"DB",
                                    nil];
    
    NSError* error = nil;
    NSData* jsonData = [NSJSONSerialization dataWithJSONObject:jsonDictionary options:kNilOptions error:&error];
    
    NSURL *url = [NSURL URLWithString:@"https://www.digitaldashgames.com/services/digitalsoccer/addtoworldbestgoals.php"];
    
    NSMutableURLRequest *request = [[NSMutableURLRequest alloc] init];
    [request setURL:url];
    [request setTimeoutInterval:240];
    [request setHTTPMethod:@"POST"];
    [request setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
    [request setValue:@"application/json" forHTTPHeaderField:@"Accept"];
    [request setHTTPBody:jsonData];
    
    NSURLResponse *response = [NSURLResponse alloc];
    error = nil;
    NSData *data = [NSURLConnection sendSynchronousRequest:request returningResponse:&response error:&error];
    
    
    if (error != nil)
    {
        NSLog(@"Exception: %@", error);
        return;
    }
    
    if (data != nil)
    {
        if (index == 1)
        {
            NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
            [defaults setInteger:playerBestGoal forKey:@"TodaysBestGoalSentScore"];
            [defaults setInteger:mYear forKey:@"TodaysBestGoalSentYear"];
            [defaults setInteger:mMonth forKey:@"TodaysBestGoalSentMonth"];
            [defaults setInteger:mDay forKey:@"TodaysBestGoalSentDay"];
        }
        return;
    }
    }
    @catch (NSException * e)
    {
        NSLog(@"Exception: %@", e);
    }

 }

@end

