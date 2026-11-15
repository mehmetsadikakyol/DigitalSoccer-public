#pragma once

#include "../msA/Util/definitions.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h> 
#include <math.h>

#include <stdio.h>
#include <sstream>

#ifndef IS_ANDROID



#ifdef IS_PC

void createApp();

#endif

#ifdef IS_IOS

void createApp(std::string pkgname);

#endif

void engineStep();

void engineInit(int width, int height, float density);

void engineSurfaceCreated();

void updateInputManager( int action, int pid, float x, float y, float z);

void pauseEngine();

void resumeEngine();

int getIntData(int index);

void sendIntData(int index, int val);

float getFloatData(int index);

void sendFloatData(int index, float val);

std::string getStringData(int index);

std::wstring getWideStringData(int index);

void sendStringData(int index, std::string val);

void sendWideStringData(int index, std::wstring val);

void sendPlateTexture( std::string text);

void sendAvatarTexture(/*Byte *bIn,*/ char *bIn, int size, std::string owner, std::string nick);


void backPressed();

void refreshOrientation();

unsigned char* getNetwotkData( int index);

unsigned char* getBestGoalReplayData(int index);

void sendNetwotkData(unsigned char* jbIn, int size, std::string sender);

void sendAchivementStatus(int index, int val);

int getAchivementStatus(int index);
	
void sendHighScore(int index, int ids, int score, std::wstring nickName, std::string country, std::string deviceId, int year, int month, int day, unsigned char* replaydata, int replaydatasize);

void saveHighScores();

void sendNickNameTexture(int index, unsigned char* jbIn, int size);

void sendSavedGame(int index, std::string saveddate, std::string filename);

#endif

// Needed on every platform: iOS calls these two directly, Android calls them through its own
// JNI export wrapper (Java_msA_Engine_game_injectCpuMatch/injectCpuShot). Unlike everything
// else above, these can't live inside the #ifndef IS_ANDROID block above.
void injectCpuMatch();

void injectCpuShot();



