#pragma once

#include "../msA/Engine/engine.h"
#include "playerData.h"

#define MAXDEFENDERS 4

class defender : public playerData
{
	
public:

	
	defender();

	void update(int defIndex);
	
	void render(int defIndex);
	
	void renderShadow(int defIndex);
	
	void load();
	
	void calculateAngles(vec3 ballPos);

	std::vector<vec3> mPosList;
	
	std::vector<float> mAngleList;
	
	std::vector<float> mAngleOffsetList;
	
	std::vector<bool> mAngleOffsetPassedList;

	int mNumberOfDefenders;
	
	
	int mSkinTypes[MAXDEFENDERS];
	int mHairTypes[MAXDEFENDERS];
	int mShoeTypes[MAXDEFENDERS];
	float mSizes[MAXDEFENDERS];

	ivec3 mHairColors[MAXDEFENDERS];


	int mActiveAnimationStates[MAXDEFENDERS];
	float mAnimationTimes[MAXDEFENDERS];
	int mActiveAnimations[MAXDEFENDERS];
	int mSecondAnimations[MAXDEFENDERS];
	float mAnimationRatios[MAXDEFENDERS];

	matrix mCurrentTransforms[MAXDEFENDERS];
};
