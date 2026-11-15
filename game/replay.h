#pragma once

#include "../msA/Engine/engine.h"

enum {
			UnknownRegion 	   		 = 0,
			SoccerGoalRegion   		 = 1,
			SoccerFieldOutRegion	 = 2,
			SoccerFieldInRegion	 	 = 3
		};

enum {
			UnknownResult 	   		 = 0,
			BallStoppedResult  		 = 1,
			TimeEndedResult			 = 2, //implement later
			MissedResult			 = 3,
			GoalResult				 = 4,
			SavedResult				 = 5, //implement later
		};

enum {
			GenericShoot 	   		 = 0,
			FreeKick   				 = 1,
	};


#define MAXDEFENDERS 4

class teamReplayData
{
	public:

		static size_t getSerializedSize();

		void serialize(unsigned char *data, size_t* cursor);

		void deserialize(unsigned char *data, size_t* cursor);

		int mShirtType;
		int mShortType;
		int mSockType;
				
		ivec3 mShirtColor1;
		ivec3 mShirtColor2;
		ivec3 mShirtColor3;
		ivec3 mShortColor1;
		ivec3 mShortColor2;
		ivec3 mSockColor1;
		ivec3 mSockColor2;
		
};

class playerReplayData : public teamReplayData
{
	public:

		size_t getSerializedSize();

		void serialize(unsigned char *data, size_t* cursor);

		void deserialize(unsigned char *data, size_t* cursor);

		int mSkinType;
		int mHairType;
		int mShoeType;
		ivec3 mHairColor1;
};

class usePlayerReplayData : public playerReplayData
{
	public:

		size_t getSerializedSize();

		void serialize(unsigned char *data, size_t* cursor);

		void deserialize(unsigned char *data, size_t* cursor);

		int mPlayerShirtNumber;
		int mBallType;
		std::wstring mPlayerNickName;
		std::string mCountry;
		std::string mRivalCountry;
};

class replayRawData 
{

public:
	int mVersion;

	size_t getSerializedSize();

	void serialize(unsigned char *data, size_t* cursor);

	void deserialize(unsigned char *data, size_t* cursor);
	
	usePlayerReplayData mUserPlayerData;
	playerReplayData mGoalKeeperReplayData;
	teamReplayData mDefenderReplayData;
	
	int mScore;

	int mNumberOfDefenders;
	
	int mSkinTypes[MAXDEFENDERS];
	int mHairTypes[MAXDEFENDERS];
	int mShoeTypes[MAXDEFENDERS];
	float mDefenderSizes[MAXDEFENDERS];
	ivec3 mHairColors1[MAXDEFENDERS];
	vec3 mDefenderPoses[MAXDEFENDERS];
	
	float mGoalKeeperSize;

	
	vec3 mBallPos;
	vec3 mGoalKeeperPos;	

	int mLeftFoot;
	int mShootType;

	int mShotPowerStars;
	int mSwerveStars;
	int mPokerFaceStars;	

	int mKeeperSizeStars;
	int mKeeperSpeedStars;
	int mKeeperAnticipitationStars;

	float mSignYawAngle;
	float mAimOffsetX;
	float mAimOffsetY;
	float mShotPowerPercent;

	

	
};



class replayData 
{

public:

	replayData();

	replayRawData mReplayRawData;

	int mShotEndResult;
	int mShotEndRegion;
	int mTargetIndex;    // topun kaleci hizasini gectigi index
	int mFirstDirekIndex;
	
	int mDirek;	
	int mFirstTouchSoccerGoalIndex;
	vec3 mTargetPos;	// topun kale cizgisi hizasini gectigi pozisyon -> rawdataya alinacak
	vec3 mGoalPos;
	
	std::vector<matrix> mBallWayList;

	std::vector<int> mGoalKeeperAnimationIdList;
	std::vector<float> mGoalKeeperAnimationTimeList;
	std::vector<vec3> mGoalKeeperPosList;
	
	
	std::vector<int> mDefenderAnimationIdList[MAXDEFENDERS];
	std::vector<float> mDefenderAnimationTimeList[MAXDEFENDERS];
	std::vector<vec3> mDefenderPosList[MAXDEFENDERS];

	bool mGoalKeeperSaved;
};
