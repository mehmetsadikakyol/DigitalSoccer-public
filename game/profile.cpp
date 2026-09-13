
#include "profile.h"
#include "footballCraftApp.h"
#include "../msA/Util/profileRepository.h"
#include "../msA/Util/fileReaderWriter.h"
#include "../msA/Util/glUtil.h"
#include <sstream>


int gProfileChunk = 4848;
int gHighScoreChunk = 4849;
int gPrdctChunk = 8624;


//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
profile::profile()
{
	mAchivementRewards[0] = 1000;
	mAchivementRewards[1] = 1000;
	mAchivementRewards[2] = 1000;
	mAchivementRewards[3] = 1000;
	mAchivementRewards[4] = 2500;
	mAchivementRewards[5] = 10000;
	mAchivementRewards[6] = 2500;
	mAchivementRewards[7] = 2500;
	mAchivementRewards[8] = 2500;
	mAchivementRewards[9] = 2500;
	mAchivementRewards[10] = 5000;
	mAchivementRewards[11] = 5000;
	mAchivementRewards[12] = 10000;
	mAchivementRewards[13] = 7000;
	mAchivementRewards[14] = 7000;
	mAchivementRewards[15] = 7000;
	mAchivementRewards[16] = 7500;
	mAchivementRewards[17] = 7500;
	mAchivementRewards[18] = 7500;
	mAchivementRewards[19] = 10000;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::save(std::string fname)
{

	if (beginSave(fname, gProfileChunk))
	{
		
		int size = getSerializedSize();
		saveInt(size);

		unsigned char* data = new unsigned char[size];		
		size_t cursor = 0;		

		serialize(data, &cursor);

		saveBuffer(data, size);

		delete [] data;

		endSave();
	}
	else
	{
		LOGE("cannot open file to save profile : %s", fname.c_str());
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::load(std::string fname)
{

	if (beginLoad(fname, gProfileChunk))
	{
		int size = loadInt();
		unsigned char* data = loadBuffer(size);	
		
		
		size_t cursor = 0;		
		deserialize(data, &cursor);

		endLoad();

		delete [] data;


		if (mDeviceId.compare(profileRepository::getMobileId()) != 0)
		{
			// TODO after fix ios apple id
			//LOGE("Critical error incorrect device id");
			//return false;
		}
		return true;
	}
	else
	{
		LOGE("cannot open profile file to load");
	}
	return false;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::createProfile()
{
	mDeviceId = profileRepository::getMobileId();
	mCountry = profileRepository::getCountryCode();

	for (int i = 0; i < 5; i++)
	{
		mRewardedDays[i] = 0;
	}

	mRatedUs = 0;

	mFirstPlayedDate = "null";
	mFirstPlayedTime = "null";
	mPlayedDayCount = 0;

	std::wstringstream p;
	p << L"Player";
	p << rand() % 100;

	std::wstringstream pt;
	pt << L"Player Team";
	pt << rand() % 100;

	mNickName = p.str();
	mTeamName = pt.str();
	
	mLanguage = "EN";
	mShirtNumber = 7;
	mPurchaseCount = 0;
	mProVersion = 0;
	mAskedForRateCount = 0;
	mFacebookLiked = 0;
	mTwitterFollowed = 0;
	mYoutubeSubscribed = 0;

	mChartInited = 0;
	mSound = 1;
	mGraphicsQuality = 1;
	mGold = 0;
	mOnlineMedals = 0;
	mOnlineWins = 0;
	mPlayedTutorial = 0;
	mTotalShots = 0;
	mTotalScore = 0;
	mBestGoalsInARow = 0;
	mBestStrikesInARow = 0;
	mBestSurvivalScore = 0;

	mSkinType = 2; 
	mShirtType = 0;
	mShortType = 0;
	mHairType = 1;
	mSockType = 0;
	mShoeType = 0;
	mBallType = 0;

	mLeftFoot = 0;
	mUnlockedStageNumber = 0;	
	mLastPlayedStageNumber = 0;

	for (int i = 1; i < 5; i++)
	{
		mUnlockedShoes[i] = 0;			 
	}

	for (int i = 1; i < 3; i++)
	{
		mUnlockedBalls[i] = 0;						 
	}

	for (int i = 0; i < 10; i++)
	{
		mBestGoals[i].mScore = 0;
	}
	for (int i = 0; i < 50; i++)
	{
		mWorldBestGoals[i].mScore = 0;
	}
	mPlayerTodaysBestGoal.mScore = 0;

	for (int i = 0; i < 5; i++)
	{
		mTodaysBestGoals[i].mScore = 0;
	}



	mUnlockedShoes[0] = 1;	
	mUnlockedBalls[0] = 1;						 

	mShotPowerStars = 1;
	mSwerveStars = 1;
	mPokerFaceStars = 1;

	mKeeperSizeStars = 1;
	mKeeperSpeedStars = 1;
	mKeeperAnticipitationStars = 1;


	mPriShirtColor.set(255,255,255);
	mSecShirtColor.set(27,0,216);
	mThiShirtColor.set(0,0,0);

	mPriShortColor.set(255,255,255);
	mSecShortColor.set(27,0,216);

	mPriSockColor.set(255,255,255);
	mSecSockColor.set(27,0,216);

	mHairColor.set(41,42,42);


	mPriShirtColorAdress.set(0,0);
	mSecShirtColorAdress.set(705,554);
	mThiShirtColorAdress.set(1023,1023);

	mPriShortColorAdress.set(0,0);
	mSecShortColorAdress.set(705,554);

	mPriSockColorAdress.set(0,0);
	mSecSockColorAdress.set(705,554);

	mHairColorAdress.set(805,1001);



	for (int i = 0; i < 20; i++)
	{
		mAchivementStatus[i] = 0;
	}
	for (int i = 0; i < 10; i++)
	{
		mReservedInt[i] = 0;
	}
	

	if (mCountry.compare("TR") == 0)
		mLanguage = "TR";



	saveProfile();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::loadProfile()
{
	std::stringstream profilePath;
	profilePath << engine::getInstance()->mGame->mSavePath;
	profilePath << "/profile.cgf";

	bool loaded = load(profilePath.str());

	if (!loaded)
	{
		loaded = loadBackupProfile();
	}
	else
	{
		LOGE("profile loaded c : %s i : %s", mCountry.c_str(), mDeviceId.c_str());
	}

  
    
	return loaded;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::loadBackupProfile()
{
	std::stringstream profilePath;
	profilePath << engine::getInstance()->mGame->mSavePath;
	profilePath << "/backupprofile.cgf";

	bool loaded = load(profilePath.str());

	return loaded;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::saveBackupProfile()
{
	std::stringstream profilePath;
	profilePath << engine::getInstance()->mGame->mSavePath;
	profilePath << "/backupprofile.cgf";

	save(profilePath.str());
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::saveProfile()
{
	std::stringstream profilePath;
	profilePath << engine::getInstance()->mGame->mSavePath;
	profilePath << "/profile.cgf";

	save(profilePath.str());

	saveBackupProfile();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::saveHighScores()
{
	std::stringstream scorePath;
	scorePath << engine::getInstance()->mGame->mSavePath;
	scorePath << "/highscoresext.lst";

	if (beginSave(scorePath.str(), gHighScoreChunk))
	{
	
		for (int i = 0; i < 5; i++)
		{
			mTodaysBestGoals[i].save();
		}

		for (int i = 0; i < 50; i++)
		{
			mWorldBestGoals[i].save();
		}
	

		endSave();
	}
	else
	{
		LOGE("cannot open file to save highscores : %s", scorePath.str().c_str());
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::loadHighScores()
{
	std::stringstream scorePath;
	scorePath << engine::getInstance()->mGame->mSavePath;
	scorePath << "/highscoresext.lst";

	if (beginLoad(scorePath.str(), gHighScoreChunk))
	{
	
		for (int i = 0; i < 5; i++)
		{
			mTodaysBestGoals[i].load();
		}
		for (int i = 0; i < 50; i++)
		{
			mWorldBestGoals[i].load();
		}
	

		endLoad();
		
		return true;
	}
	else
	{
		LOGE("cannot open highscore file to load");
	}
	return false;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::deleteProfile()
{
	{
		std::stringstream profilePath;
		profilePath << engine::getInstance()->mGame->mSavePath;
		profilePath << "/backupprofile.cgf";

		deleteFile(profilePath.str());
	}
	{
		std::stringstream profilePath;
		profilePath << engine::getInstance()->mGame->mSavePath;
		profilePath << "/profile.cgf";

		deleteFile(profilePath.str());
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
goal::goal()
{

	mId = 0;
	mNickName = L"";
	mCountry = "US";	
	mDeviceId = "";
	mScore = 0;
	mYear = 2017;
	mMonth = 1;
	mDay = 1;

	mReplaySize = 0;
	mReplayData = NULL;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
savedGame::savedGame()
{

	mValid = false;
	mSavedDate = "01.01.2017";
	mFileName = "Skill Count : 0 - Gold : 0";	

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t goal::getSerializedSize()
{
	return (sizeof(int) * 6 +
		sizeof(int) * 3 + //lenght for strs
		sizeof(char) * (mDeviceId.length() + mCountry.length() + mReplaySize) + 
		sizeof(wchar_t) * mNickName.length());
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void goal::serialize(unsigned char *data, size_t* cursor)
{
	int size = mDeviceId.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c = mDeviceId[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char); 
    }

	size = mCountry.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c = mCountry[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char); 
    }

	size = mNickName.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c = mNickName[i];		
		memcpy(&data[(*cursor)], &c, sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);       
    }
	

	memcpy(&data[(*cursor)], &mId, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mScore, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mYear, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mMonth, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mDay, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mReplaySize, sizeof(int));
	(*cursor) += sizeof(int);

	if (mReplaySize > 0)
	{
		memcpy(&data[(*cursor)], mReplayData, sizeof(unsigned char) * mReplaySize);
		(*cursor) += sizeof(unsigned char) * mReplaySize;
	}


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void goal::deserialize(unsigned char *data, size_t* cursor)
{
	mNickName = L"";
	mCountry = "";
	mDeviceId = "";

	
	int size;
    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mDeviceId += c;
    }

    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mCountry += c;
    }

    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c;		
		memcpy(&c, &data[(*cursor)], sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);  
		mNickName += c;
    }


	memcpy(&mId, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mScore, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mYear, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mMonth, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mDay, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mReplaySize, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);


	if (mReplaySize > 0)
	{
		mReplayData = new unsigned char[mReplaySize];
		memcpy(mReplayData, &data[(*cursor)], sizeof(unsigned char) * mReplaySize);
		(*cursor) += sizeof(unsigned char) * mReplaySize;
	}
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void goal::save()
{
	saveInt(mId);			
	saveWideString(mNickName);
	saveString(mCountry);
	saveString(mDeviceId);
	saveInt(mScore);
	saveInt(mYear);
	saveInt(mMonth);
	saveInt(mDay);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void goal::load()
{
	mId = loadInt();			
	mNickName = loadWideString();
	mCountry = loadString();
	mDeviceId = loadString();
	mScore = loadInt();			
	mYear = loadInt();			
	mMonth = loadInt();			
	mDay = loadInt();			
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t profile::getSerializedSize()
{
	return (sizeof(int) * 81 +
		sizeof(int) * 7 + //lenght for strs
		sizeof(char) * (mDeviceId.length() + mCountry.length() + mLanguage.length() + mFirstPlayedDate.length() + mFirstPlayedTime.length()) + 
		sizeof(wchar_t) * (mNickName.length() + mTeamName.length()) +
		ivec3::getSerializedSize() * 8 +
		ivec2::getSerializedSize() * 8 +
		mPlayerTodaysBestGoal.getSerializedSize() +
		mBestGoals[0].getSerializedSize() +
		mBestGoals[1].getSerializedSize() +
		mBestGoals[2].getSerializedSize() +
		mBestGoals[3].getSerializedSize() +
		mBestGoals[4].getSerializedSize() +
		mBestGoals[5].getSerializedSize() +
		mBestGoals[6].getSerializedSize() +
		mBestGoals[7].getSerializedSize() +
		mBestGoals[8].getSerializedSize() +
		mBestGoals[9].getSerializedSize());

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::serialize(unsigned char *data, size_t* cursor)
{

	int size = getSerializedSize();
	memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

	size = mDeviceId.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c = mDeviceId[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char); 
    }

	size = mCountry.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c = mCountry[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char); 
    }

	size = mLanguage.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c = mLanguage[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char); 
    }

	size = mFirstPlayedDate.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c = mFirstPlayedDate[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char); 
    }

	size = mFirstPlayedTime.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c = mFirstPlayedTime[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char); 
    }

	size = mNickName.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c = mNickName[i];		
		memcpy(&data[(*cursor)], &c, sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);       
    }
	
	size = mTeamName.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c = mTeamName[i];
		memcpy(&data[(*cursor)], &c, sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);
    }



	memcpy(&data[(*cursor)], &mShirtNumber, sizeof(int));
	(*cursor) += sizeof(int);

	
	memcpy(&data[(*cursor)], &mAskedForRateCount, sizeof(int));
	(*cursor) += sizeof(int);

	
	memcpy(&data[(*cursor)], &mPurchaseCount, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mProVersion, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mFacebookLiked, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mTwitterFollowed, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mYoutubeSubscribed, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mChartInited, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mSound, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mGraphicsQuality, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mGold, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mPlayedTutorial, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mTotalShots, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mTotalScore, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mBestGoalsInARow, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mBestStrikesInARow, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mBestSurvivalScore, sizeof(int));
	(*cursor) += sizeof(int);

	

	memcpy(&data[(*cursor)], &mOnlineMedals, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mOnlineWins, sizeof(int));
	(*cursor) += sizeof(int);

	

	memcpy(&data[(*cursor)], &mRatedUs, sizeof(int));
	(*cursor) += sizeof(int);
		
	memcpy(&data[(*cursor)], &mPlayedDayCount, sizeof(int));
	(*cursor) += sizeof(int);

	for (int i = 0; i < 5; i++)
	{
		memcpy(&data[(*cursor)], &mRewardedDays[i], sizeof(int));
		(*cursor) += sizeof(int);
	}


	for (int i = 0; i < 20; i++)		
	{
		memcpy(&data[(*cursor)], &mAchivementStatus[i], sizeof(int));
		(*cursor) += sizeof(int);		 
	}
	for (int i = 0; i < 10; i++)		
	{
		memcpy(&data[(*cursor)], &mReservedInt[i], sizeof(int));
		(*cursor) += sizeof(int);		 
	}
	

	memcpy(&data[(*cursor)], &mShotPowerStars, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mSwerveStars, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mPokerFaceStars, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mKeeperSizeStars, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mKeeperSpeedStars, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mKeeperAnticipitationStars, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mSkinType, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mShirtType, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mShortType, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mHairType, sizeof(int));
	(*cursor) += sizeof(int);
		
	memcpy(&data[(*cursor)], &mSockType, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mShoeType, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mBallType, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mLeftFoot, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mUnlockedStageNumber, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mLastPlayedStageNumber, sizeof(int));
	(*cursor) += sizeof(int);


	for (int i = 0; i < 5; i++)
	{
		memcpy(&data[(*cursor)], &mUnlockedShoes[i], sizeof(int));
		(*cursor) += sizeof(int);		 
	}

	for (int i = 0; i < 3; i++)
	{
		memcpy(&data[(*cursor)], &mUnlockedBalls[i], sizeof(int));
		(*cursor) += sizeof(int);					 
	}

	mPriShirtColor.serialize(data, cursor);
	mSecShirtColor.serialize(data, cursor);
	mThiShirtColor.serialize(data, cursor);
	mPriShortColor.serialize(data, cursor);
	mSecShortColor.serialize(data, cursor);
	mPriSockColor.serialize(data, cursor);
	mSecSockColor.serialize(data, cursor);
	mHairColor.serialize(data, cursor);

	mPriShirtColorAdress.serialize(data, cursor);
	mSecShirtColorAdress.serialize(data, cursor);
	mThiShirtColorAdress.serialize(data, cursor);
	mPriShortColorAdress.serialize(data, cursor);
	mSecShortColorAdress.serialize(data, cursor);
	mPriSockColorAdress.serialize(data, cursor);
	mSecSockColorAdress.serialize(data, cursor);
	mHairColorAdress.serialize(data, cursor);

	mPlayerTodaysBestGoal.serialize(data, cursor);
	for (int i = 0; i < 10; i++)
	{
		mBestGoals[i].serialize(data, cursor);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::deserialize(unsigned char *data, size_t* cursor)
{
	mNickName = L"";
	mTeamName = L"";
	mCountry = "";
	mDeviceId = "";
	mLanguage = "";
	mFirstPlayedDate = "";
	mFirstPlayedTime = "";

	
	int size;

	memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mDeviceId += c;
    }

    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mCountry += c;
    }

	memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mLanguage += c;
    }

	memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mFirstPlayedDate += c;
    }

	memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mFirstPlayedTime += c;
    }

    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c;		
		memcpy(&c, &data[(*cursor)], sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);  
		mNickName += c;
    }

    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c;
		memcpy(&c, &data[(*cursor)], sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);
		mTeamName += c;
    }



	memcpy(&mShirtNumber, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	

	
	memcpy(&mAskedForRateCount, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	
	memcpy(&mPurchaseCount, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mProVersion, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mFacebookLiked, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mTwitterFollowed, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mYoutubeSubscribed, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	
	memcpy(&mChartInited, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mSound, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mGraphicsQuality, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mGold, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mPlayedTutorial, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mTotalShots, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mTotalScore, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mBestGoalsInARow, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mBestStrikesInARow, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	

	memcpy(&mBestSurvivalScore, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	

	memcpy(&mOnlineMedals, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mOnlineWins, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	
	memcpy(&mRatedUs, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mPlayedDayCount, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	for (int i = 0; i < 5; i++)		
	{
		memcpy(&mRewardedDays[i], &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);
	}



	for (int i = 0; i < 20; i++)		
	{
		memcpy(&mAchivementStatus[i], &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);		 
	}

	for (int i = 0; i < 10; i++)		
	{
		memcpy(&mReservedInt[i], &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);		 
	}
	

	memcpy(&mShotPowerStars, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mSwerveStars, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mPokerFaceStars, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mKeeperSizeStars, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mKeeperSpeedStars, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mKeeperAnticipitationStars, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mSkinType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mShirtType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mShortType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mHairType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	memcpy(&mSockType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mShoeType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
		
	memcpy(&mBallType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mLeftFoot, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mUnlockedStageNumber, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mLastPlayedStageNumber, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);


	for (int i = 0; i < 5; i++)
	{
		memcpy(&mUnlockedShoes[i], &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);				 
	}

	for (int i = 0; i < 3; i++)
	{
		memcpy(&mUnlockedBalls[i], &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);						 
	}

	mPriShirtColor.deserialize(data, cursor);
	mSecShirtColor.deserialize(data, cursor);
	mThiShirtColor.deserialize(data, cursor);
	mPriShortColor.deserialize(data, cursor);
	mSecShortColor.deserialize(data, cursor);
	mPriSockColor.deserialize(data, cursor);
	mSecSockColor.deserialize(data, cursor);
	mHairColor.deserialize(data, cursor);

	mPriShirtColorAdress.deserialize(data, cursor);
	mSecShirtColorAdress.deserialize(data, cursor);
	mThiShirtColorAdress.deserialize(data, cursor);
	mPriShortColorAdress.deserialize(data, cursor);
	mSecShortColorAdress.deserialize(data, cursor);
	mPriSockColorAdress.deserialize(data, cursor);
	mSecSockColorAdress.deserialize(data, cursor);
	mHairColorAdress.deserialize(data, cursor);

	mPlayerTodaysBestGoal.deserialize(data, cursor);
	for (int i = 0; i < 10; i++)
	{
		mBestGoals[i].deserialize(data, cursor);
	}
}
