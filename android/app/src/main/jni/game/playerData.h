#pragma once

#include "../msA/Engine/engine.h"
#include <string>


enum PlayerTypeEnum
{
	UserPlayer				= 0,
	GoalKeeper				= 1,
	DefenderPlayer			= 2,
	MultiPlayer				= 3,
};

class playerData 
{
	
public:

	
	playerData();

	PlayerTypeEnum mPlayerType;
	
	int mShortType;
	int mShirtType;
	int mHairType;
	int mSkinType;
	int mSockType;
	int mShoeType;
	int mBallType;
	
	ivec3 mShortColor1;
	ivec3 mShortColor2;
	ivec3 mShirtColor1;
	ivec3 mShirtColor2;
	ivec3 mShirtColor3;
	ivec3 mSockColor1;
	ivec3 mSockColor2;
	ivec3 mHairColor1;
	
	
	matrix mCurrentTransform;

	int mActiveAnimationState;
	float mAnimationTime;
	int mActiveAnimation;
	int mSecondAnimation;
	float mAnimationRatio;

};
