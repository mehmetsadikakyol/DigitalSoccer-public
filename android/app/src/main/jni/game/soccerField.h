#pragma once

#include "../msA/Engine/engine.h"

#define SOCCER_NET_MODEL_COUNT 91
#define PHOTO_FLASH_COUNT 30

class soccerField 
{
	
public:

	float mSoccerFieldLenght;
	float mSoccerFieldWidth;
	
	float mSoccerGoalHeight;
	float mSoccerGoalWidth;
	
	float mPenaltyLine;
	
	float mGoalDirekRadius;
	
	soccerField();

	void update();
	
	void render();

	void postRender();
	
	void load();

	model* mSoccerFieldModel;
	
	model* mSoccerGoalModel;

	model* mSoccerNetModels[SOCCER_NET_MODEL_COUNT];
	
	model* mSoccerBackStadiumModel;

	model* mSoccerFrontStadiumModel;
    
    model* mSoccerFrontSupporterModel;

	model* mSoccerBackSupporterModel;
    ////////////////////////////////////////////////////////////
	model* mSoccerSupporterFlashModel;
	GLint uIntensity;
	float mIntensityTimer;
	float mIntensityValues[PHOTO_FLASH_COUNT];
	float mIntensityStartValues[PHOTO_FLASH_COUNT];
   ////////////////////////////////////////////////////////////
    model* mSoccerFrontCatiModel;

	model* mSoccerBackCatiModel;
    
    model* mSoccerFrontAdvertisementModel;

	model* mSoccerBackAdvertisementModel;
    
    model* mL1Model;
    
    model* mL2Model;
    
    model* mL3Model;
    
    model* mFrontFlagModel;
    
    model* mFrontFlagDepModel;

	model* mBackFlagModel;
    
    model* mBackFlagDepModel;

    image* mSky;
	
	GLint uViewDir;

	float mNetAnimationTime;
};
