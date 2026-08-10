#pragma once

#include "../msA/Engine/engine.h"
#include "replay.h"



#define MAXSHOOTS 5

class stageRawData 
{

public:

	size_t getSerializedSize();

	void serialize(unsigned char *data, size_t* cursor);

	void deserialize(unsigned char *data, size_t* cursor);
	
	
	playerReplayData mGoalKeeperReplayData;
	teamReplayData mDefenderReplayData;

	std::wstring mTeamName;
	std::string mCountry;
		
	int mNumberOfDefenders;
	
	int mSkinTypes[MAXDEFENDERS];
	int mHairTypes[MAXDEFENDERS];
	int mShoeTypes[MAXDEFENDERS];
	float mDefenderSizes[MAXDEFENDERS];
	ivec3 mHairColors1[MAXDEFENDERS];
	
	float mGoalKeeperSize;

	
	vec3 mBallPos[MAXSHOOTS];
	vec3 mGoalKeeperPos[MAXSHOOTS];	
	vec3 mDefenderPoses[MAXDEFENDERS][MAXSHOOTS];
	int mShootType[MAXSHOOTS];
	
	int mShotPowerStars;
	int mSwerveStars;
	int mPokerFaceStars;	

	int mKeeperSizeStars;
	int mKeeperSpeedStars;
	int mKeeperAnticipitationStars;

	//////////////////////////
	int mDifficulty; // this value will not be serialized must be settled when loading
	
};


