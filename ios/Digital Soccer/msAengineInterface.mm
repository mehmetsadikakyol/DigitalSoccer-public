//
//  msAengineInterface.m
//  Football Craft
//
//  Created by Raster Studios on 14.10.2013.
//  Copyright (c) 2013 Raster Studios. All rights reserved.
//

#import "msAengineInterface.h"
#import "sharedcode/game/interface.h"

@implementation msAengineInterface


+ (void)createApp : (NSString*) path : (NSString*) deviceId : (NSString*) cntry : (NSString*) savePath
{
    const char *cpath = [path fileSystemRepresentation];
    std::string appPath(cpath);
    
    const char *scpath = [savePath fileSystemRepresentation];
    std::string sappPath(scpath);
    
    std::string deviceID([deviceId UTF8String]);
    std::string countryCode([cntry UTF8String]);
    
    sendStringData(1, deviceID);
    sendStringData(2, countryCode);
    sendStringData(3, sappPath);
    
    unsigned long long avMemory = [NSProcessInfo processInfo].physicalMemory / (1024 * 1024);
    
    if (avMemory <= 512) {
        sendIntData(99, 1); // low device
    }
    
    createApp( appPath);
}

+ (void)initEngine: (int) width : (int) height 
{
    UIScreen *mainScreen = [UIScreen mainScreen];

    
    
    float den = [mainScreen scale];
    if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
        den = [mainScreen nativeScale];
    
    
    NSLog(@"screen size : %i, %i, %f", width, height, den);
    
    engineInit(width, height, den);
    engineSurfaceCreated();
}

+ (void)restoreSurface
{
    engineSurfaceCreated();
}


+ (void)stepEngine
{
    engineStep();
}

+ (void)updateInput: (int) action : (int) pid : (float) x : (float) y
{
    updateInputManager( action,  pid, x,  y, 0);
}

+ (void)pauseGame
{
    pauseEngine();
}

+ (void)resumeGame
{
    resumeEngine();
}

+ (void)sendInt: (int) index : (int) val
{
    sendIntData(index, val);
}

+ (int)getInt: (int) index
{
    return getIntData(index);
}

+ (float)getFloat: (int) index
{
    return getFloatData(index);
}

+ (void)sendFloat: (int) index : (float) val
{
    sendFloatData(index, val);
}



+ (NSString*) getString: (int) index
{
    return [NSString stringWithCString:getStringData(index).c_str() encoding:NSUTF8StringEncoding];
}

+ (void)sendString: (int) index : (NSString*) val
{
    std::string vals([val UTF8String]);
    sendStringData(index, vals);
}

+ (void)sendSavedGam: (int) index : (NSString*) saveddate : (NSString*) filename
{
    std::string val1([saveddate UTF8String]);
    std::string val2([filename UTF8String]);
    
    sendSavedGame(index, val1, val2);

}

+ (void)sendWideString: (int) index : (NSString*) val
{
    NSData* data = [ val dataUsingEncoding : NSUTF32LittleEndianStringEncoding ];
    std::wstring vals = std::wstring ( (wchar_t*) [ data bytes ], [ data length] / sizeof ( wchar_t ) );
    
    sendWideStringData(index, vals);
}

+ (NSString*) getWideString: (int) index
{
    std::wstring ws = getWideStringData(index);
    
    char* data = (char*)ws.data();
    unsigned size = ws.size() * sizeof(wchar_t);
    
    NSString* result = [[NSString alloc] initWithBytes:data length:size encoding:NSUTF32LittleEndianStringEncoding];
    
    return result;
}

+ (void)sendPlate: (NSString*) plate
{
    std::string vals([plate UTF8String]);
    
    sendPlateTexture(vals);
}

+ (unsigned  char*)getNetwotkMsg: (int) index
{
    unsigned char* pdata = getNetwotkData(index);
 
    return pdata;
}

+ (void)sendNetwotkMsg: (unsigned  char*) pdata : (int) size : (NSString*) sender
{
    std::string vals([sender UTF8String]);
    sendNetwotkData(pdata, size, vals);
}

+ (void)sendPlayerInfo: (char*) bIn : (int) size : (NSString*) sender : (NSString*) nick
{
    std::string senders([sender UTF8String]);
    std::string nicks([nick UTF8String]);
    sendAvatarTexture(bIn, size, senders, nicks);
}

+ (void)sendAchivement: (int) index : (int) val
{
    sendAchivementStatus(index, val);
}

+ (int)getAchivement: (int) index
{
    return getAchivementStatus(index);
}

+ (void)saveHiScores
{
    saveHighScores();
}

+ (void)sendHiScores: (int) index : (int) ids : (int) score :(NSString*) nickname : (NSString*) country : (NSString*) deviceId : (int) year : (int) month : (int) day : (unsigned  char*) replaydata : (int) replaydatasize
{
    NSData* data = [ nickname dataUsingEncoding : NSUTF32LittleEndianStringEncoding ];
    std::wstring vals = std::wstring ( (wchar_t*) [ data bytes ], [ data length] / sizeof ( wchar_t ) );

    sendHighScore(index, ids, score, vals, [country UTF8String], [deviceId UTF8String], year, month, day,  replaydata, replaydatasize);
}

+ (unsigned  char*)getBestGoalRepData: (int) index
{
    return getBestGoalReplayData(index);
}

+ (void)sendNickName: (NSString*) name : (int) index;
{
    int number = getIntData(80 + index);
    
    /*for (NSString* family in [UIFont familyNames]) {
        NSLog(@"%@", family);
        
        for (NSString* name in [UIFont fontNamesForFamilyName: family]) {
            NSLog(@"  %@", name);
        }
    }*/
    
    UIImage *shirtImage = [UIImage imageNamed:@"templatenull.png"];
    UIFont *font = [UIFont fontWithName:@"ArialRoundedMTBold" size:48];
    UIFont *font2 = [UIFont fontWithName:@"ArialRoundedMTBold" size:200];
    
    UIGraphicsBeginImageContext(shirtImage.size);
    [shirtImage drawInRect:CGRectMake(0,0,shirtImage.size.width,shirtImage.size.height)];
    
    
    
    /// Make a copy of the default paragraph style
    NSMutableParagraphStyle *paragraphStyle = [[NSParagraphStyle defaultParagraphStyle] mutableCopy];
    /// Set line break mode
    paragraphStyle.lineBreakMode = NSLineBreakByCharWrapping;
    /// Set text alignment
    paragraphStyle.alignment = NSTextAlignmentCenter;
    
    NSDictionary *attributes = @{ NSFontAttributeName: font,
                                  NSParagraphStyleAttributeName: paragraphStyle,
                                  NSForegroundColorAttributeName: [UIColor whiteColor]};
    
    NSDictionary *attributes2 = @{ NSFontAttributeName: font2,
                                  NSParagraphStyleAttributeName: paragraphStyle,
                                NSForegroundColorAttributeName: [UIColor whiteColor]};
    
    CGSize stringBoundingBox = [name sizeWithAttributes:attributes];
    int xOff = (128 - stringBoundingBox.width / 2);
    xOff = 0;
    
    CGRect rect = CGRectMake(xOff, 0, shirtImage.size.width, shirtImage.size.height);
    [name drawInRect:rect withAttributes:attributes];
    
    
    NSString *str = [NSString stringWithFormat:@"%i",number];
    stringBoundingBox = [str sizeWithAttributes:attributes2];
    xOff = (128 - stringBoundingBox.width / 2);
     xOff = 0;
   
    CGRect rect2 = CGRectMake(xOff, 36, shirtImage.size.width , shirtImage.size.height );
    [str drawInRect:rect2 withAttributes:attributes2];
    
    
    UIImage *newImage = UIGraphicsGetImageFromCurrentImageContext();
    UIGraphicsEndImageContext();
    
    
    NSData *imageData = UIImageJPEGRepresentation(newImage, 0.5f);
    NSUInteger len = [imageData length];
    Byte *byteData= (Byte*)malloc(len);
    [imageData  getBytes:byteData length:len];
    
    
    sendNickNameTexture( index, byteData, (int)len);
}

+ (void)injectCpuMatch
{
    injectCpuMatch();
}

+ (void)injectCpuShot
{
    injectCpuShot();
}

//
@end
