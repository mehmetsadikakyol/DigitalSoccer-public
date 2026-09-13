#pragma once

#include "../msA/Engine/engine.h"



class replayManager 
{
	
public:

	
	replayManager();

	void update();

	int mReplayShowCount;
	
	bool mGoodGoalReplayFinished;
	
	bool mReplayLoaded;
	
	
	float mCamBallPosX;
	float mCamBallPosY;
	float mCamBallPosZ;
	
	bool mCamLinePassed;

};
