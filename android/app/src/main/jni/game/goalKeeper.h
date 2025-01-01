#pragma once

#include "../msA/Engine/engine.h"
#include "playerData.h"
#include <string>


class goalKeeper : public playerData
{
	
public:

	
	goalKeeper();

	void update();
	
	void render();
	
	void renderShadow();
	
	void load();
	
	std::string mTeamName;
	vec3 mPos;
	
	float mAngle;
	
	float mSize;
	float mSpeed;
	//float mAnticipation;
	

	int mInterpolateAnimationId;
	int mInterpolateIndexId;
	int mInterpolateCount;
	int mFid;
	int mPreIndex;

};
