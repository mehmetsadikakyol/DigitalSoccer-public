#pragma once

#include "../msA/Engine/engine.h"
#include "playerData.h"
#include <string>
#include "../msA/Util/bitmapInterface.h"


enum AnimationTypeEnum
{
	PlayerIdle1					= 0,
	PlayerIdle2					= 1,
	PlayerIdle3					= 2,
	PlayerKickRight				= 3,
	PlayerKickLeft				= 4,
	PlayerPenaltyKickRight		= 5, // dene
	PlayerPenaltyKickLeft		= 6, // dene	
	PlayerJump					= 7,
	PlayerVictory1				= 8,
	PlayerVictory2				= 9,
	PlayerDefeat1				= 10,
	PlayerDefeat2				= 11,	
	GoalKeeperIdle1				= 12,
	GoalKeeperMoveLeft			= 13,
	GoalKeeperMoveRight			= 14,
	GoalKeeperSaveDown			= 15,
	GoalKeeperSaveUp			= 16,
	GoalKeeperSaveLeftUp		= 17,
	GoalKeeperSaveRightUp		= 18,
	GoalKeeperSaveLeftDown		= 19,
	GoalKeeperSaveRightDown		= 20,
	GoalKeeperSaveLeftMiddle	= 21,
	GoalKeeperSaveRightMiddle	= 22,
	GoalKeeperSaveBlock			= 23,
	GoalKeeperMoveLeftHalf		= 24,
	GoalKeeperMoveRightHalf		= 25,
	PlayerMoveBack				= 26,
	NumberOfAnimationTypes		= 27
};



class playerGraphics 
{
	
public:

	
	playerGraphics();

	void render(playerData* pData);
	
	void renderShadow(playerData* pData, int defIndex = 0);
	
	void load();

	void restoreGPUDatas();

	void createColorTextures(bool onlyPlayer);

	void createColorTexture(playerData* pData);

	model* mPlayerModel;
	model* mGoalKeeperPhyModel;
	model* mDefenderPhyModel;
	
	GLint uShortColor1;
	GLint uShortColor2;
	GLint uShirtColor1;
	GLint uShirtColor2;
	GLint uShirtColor3;
	GLint uSockColor1;
	GLint uSockColor2;
	GLint uHairColor1;
	GLint uSkinColor1;

	GLint uShoeColor1;
	GLint uShortType1;
	GLint uShirtType1;
	GLint uShirtType2;


	texture *mDynamicTexture;
	texture *mDynamicTextureGoalKeeper;
	texture *mDynamicRivalTexture;

	GLint uHairColor1forExtraModel;
	GLint uHairEyePos;


	GLint uEyePos;

	GLint uShirtColorEx;

	GLint uEyePosEx;

	GLint uEyePosEx2;

	GLint uEyePosEx3;
	GLint uHairColorEx3;
	GLint uSkinColorEx3;
	
	bool mReadyForRender;
	
	model* mShadowModel;
	
	int mPosRefIndex;
	int mHairVertedId;
	int mLeftHandVertedId;
	int mRightHandVertedId;

	int getVertexId(float u1, float u2, float v1, float v2);

	

	model* mHairModels[3];
	model* mLeftGloveModel;
	model* mRightGloveModel;

	program* mDynamicProgram;
	program* mTextDynamicProgram;
	program* mStaticProgram;
	program* mDefenderStaticProgram;

	bitmapInterface* bitmapTypes;
    bitmapInterface* bitmapParts2;
    bitmapInterface* bitmapParts1;
	bitmapInterface* bitmapDetail;
	bitmapInterface* bitmapSpecular;

	bitmapInterface* defTexture;
};
