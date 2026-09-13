#pragma once

#include "../msA/Engine/engine.h"
#include "../msA/Util/vec3.h"
#include <string>


class savedGame
{
public:
	savedGame();
	
	bool mValid;

	std::string mFileName;
	std::string mSavedDate;
	
};


class goal
{
public:
	goal();
	
	void save();

	void load();

	int mId;
	std::wstring mNickName;
	std::string mCountry;
	int mScore;
	std::string mDeviceId;
	int mYear;
	int mMonth;
	int mDay;

	int mReplaySize;
	unsigned char* mReplayData;

	size_t getSerializedSize();

	void serialize(unsigned char *data, size_t* cursor);

	void deserialize(unsigned char *data, size_t* cursor);
};



class profile
{
	
public:

	 
	profile();

	void saveProfile();

	bool loadProfile();

	void saveBackupProfile();

	bool loadBackupProfile();

	void createProfile();

	void deleteProfile();

	void saveHighScores();

	bool loadHighScores();

	size_t getSerializedSize();

	void serialize(unsigned char *data, size_t* cursor);

	void deserialize(unsigned char *data, size_t* cursor);

private:

	void save(std::string fname);

	bool load(std::string fname);


	bool loadPrdct(std::string fname);

	void savePrdct(std::string fname);

	

public:


	std::string mFirstPlayedDate;
	std::string mFirstPlayedTime;
	
	int mPlayedDayCount;
	int mRewardedDays[5];

	int mRatedUs;

	std::string mDeviceId;
	std::string mCountry;
	std::string mLanguage;
	std::wstring mNickName;
	std::wstring mTeamName;
	int mShirtNumber;

	int mUnlockedStageNumber;
	int mLastPlayedStageNumber;

	int mAskedForRateCount;
	int mProVersion;
	int mPurchaseCount;
	int mFacebookLiked;
	int mTwitterFollowed;
	int mYoutubeSubscribed;
	int mChartInited;
	int mSound;
	int mGraphicsQuality;
	int mGold;
	int mOnlineMedals;
	int mOnlineWins;
	int mPlayedTutorial;
	int mTotalShots;
	int mTotalScore;
	int mBestGoalsInARow;
	int mBestStrikesInARow;
	int mBestSurvivalScore;
	

	int mShotPowerStars;
	int mSwerveStars;
	int mPokerFaceStars;	

	int mKeeperSizeStars;
	int mKeeperSpeedStars;
	int mKeeperAnticipitationStars;


	int mShirtType;
	int mShortType;
	int mHairType;
	int mSockType;
	int mSkinType;
	int mShoeType;
	int mBallType;
	
	int mLeftFoot;

	int mUnlockedShoes[5];
	int mUnlockedBalls[3];

	ivec3 mPriShirtColor;
	ivec3 mSecShirtColor;
	ivec3 mThiShirtColor;

	ivec3 mPriShortColor;
	ivec3 mSecShortColor;

	ivec3 mPriSockColor;
	ivec3 mSecSockColor;

	
	ivec3 mHairColor;
	
	ivec2 mPriShirtColorAdress;
	ivec2 mSecShirtColorAdress;
	ivec2 mThiShirtColorAdress;

	ivec2 mPriShortColorAdress;
	ivec2 mSecShortColorAdress;

	ivec2 mPriSockColorAdress;
	ivec2 mSecSockColorAdress;

	ivec2 mHairColorAdress;	
	
	int mAchivementStatus[20];
	int mAchivementRewards[20];
	int mReservedInt[10];

	goal mBestGoals[10];
	goal mPlayerTodaysBestGoal;
	goal mWorldBestGoals[50];
	goal mTodaysBestGoals[5];

	savedGame mSavedGames[5];
};
