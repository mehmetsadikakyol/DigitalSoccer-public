//
//  ScoreRefresher.h
//  Football Craft
//
//  Created by Raster Studios on 08.11.2013.
//  Copyright (c) 2013 Raster Studios. All rights reserved.
//

#import <Foundation/Foundation.h>




@interface ScoreRefresher : NSObject
{
    
    int mYear;
    
    int mMonth;
    
    int mDay;
}



- (id) init;

- (void) execute;

- (void) getDate;

- (bool) getTodaysBestScores;

- (bool) getWorldBestScores;

- (void) sendPlayerBestGoal : (int) index;



@end


