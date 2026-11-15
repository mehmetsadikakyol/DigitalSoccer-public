#pragma once

#include "../msA/Engine/engine.h"
#include "../msA/Graphics/dynamicModelBasement.h"



class ball 
{
	
public:

	vec3 mBallPos;
	vec3 mCurrentBallPos;
	vec3 mBallPreviousPos;
	vec3 mBallVector;
	vec3 mBallPreviousVector;
	float mBallHorizontalAngle;
    float mBallRollAngle;
	float mBallVerticalAngle;
	float mRadius;
    
    float verticalSpeed;

	int mFirstTouchSoccerGoalIndex;
	
	
	ball();
	
	void update();
	
	void render();
	
	void renderBallWay();
	
	void renderShadow();
	
	void load();
	
	float mHeightOffset;
	float mDepthOffset;

	model* mBallModel;
	
	dynamicModelBasement* mBallWayEffect;
	
	GLint uAlphaFactor;
	GLint uEyePos;
	float mPreviousDifLen;
	
	int mBallWayIndex;
	
	texture* mBalltextures[3];

	float mGoalEffectTimer;

	float mCurrentRatio;
};
