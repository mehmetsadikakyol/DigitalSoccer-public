#pragma once

#include "replay.h"
#include "../msA/Engine/engine.h"
#include "../msA/Util/networkMessage.h"


class stillConnectedNetworkInfo : public networkMessage
{
public:
	stillConnectedNetworkInfo()
	{
		mMessageType = 1;
		mSize = 0;
	}

	virtual void deserialize(unsigned char* data)
	{
		size_t c = 8;
		size_t* cursor = &c;

		mMessageType = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

		mSize = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];

	}

	virtual unsigned char* serialize()
	{
		unsigned char* data = new unsigned char[8];
		size_t c = 8;
		size_t* cursor = &c;

		data[0] = (mMessageType >> 24) & 0xFF;
		data[1] = (mMessageType >> 16) & 0xFF;
		data[2] = (mMessageType >> 8) & 0xFF;
		data[3] = mMessageType & 0xFF;

		data[4] = (mSize >> 24) & 0xFF;
		data[5] = (mSize >> 16) & 0xFF;
		data[6] = (mSize >> 8) & 0xFF;
		data[7] = mSize & 0xFF;

		return data;
	}
};

class initNetworkInfo : public networkMessage
{
public:
	initNetworkInfo()
	{
		mMessageType = 2;
	}

	virtual void deserialize(unsigned char* data)
	{
		mTeamName = L"";
		size_t c = 8;
		size_t* cursor = &c;

		mMessageType = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

		mSize = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];

		
		memcpy(&mReplayVersion, &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		int size;
		memcpy(&size, &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		for(int i = 0; i < size; i++)
		{
			wchar_t c;		
			memcpy(&c, &data[(*cursor)], sizeof(wchar_t));
			(*cursor) += sizeof(wchar_t);  
			mTeamName += c;
		}

		mUserPlayerData.deserialize(data, cursor);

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

		memcpy(&mOnlineMedals, &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		for (int i = 0; i < 5; i++)
		{
			mBallPoses[i].deserialize(data, cursor);
			mKeeperPoses[i].deserialize(data, cursor);
			mDefenderPoses[i].deserialize(data, cursor);
		}

	}

	virtual int getSerializedSize()
	{
		mSize = mUserPlayerData.getSerializedSize() + sizeof(int) * 9 + vec3::getSerializedSize() * 15 + sizeof(wchar_t) * mTeamName.length();
		return mSize;
	}

	virtual unsigned char* serialize()
	{
		getSerializedSize();
		unsigned char* data = new unsigned char[8 + mSize];

		size_t c = 8;
		size_t* cursor = &c;

		data[0] = (mMessageType >> 24) & 0xFF;
		data[1] = (mMessageType >> 16) & 0xFF;
		data[2] = (mMessageType >> 8) & 0xFF;
		data[3] = mMessageType & 0xFF;

		data[4] = (mSize >> 24) & 0xFF;
		data[5] = (mSize >> 16) & 0xFF;
		data[6] = (mSize >> 8) & 0xFF;
		data[7] = mSize & 0xFF;

		memcpy(&data[(*cursor)], &mReplayVersion, sizeof(int));
		(*cursor) += sizeof(int);		

		int size = mTeamName.length();
		memcpy(&data[(*cursor)], &size, sizeof(int));
		(*cursor) += sizeof(int);

		for(int i = 0; i < size; i++)
		{
			wchar_t c = mTeamName[i];		
			memcpy(&data[(*cursor)], &c, sizeof(wchar_t));
			(*cursor) += sizeof(wchar_t);       
		}

		mUserPlayerData.serialize(data, cursor);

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

		memcpy(&data[(*cursor)], &mOnlineMedals, sizeof(int));
		(*cursor) += sizeof(int);

		for (int i = 0; i < 5; i++)
		{
			mBallPoses[i].serialize(data, cursor);
			mKeeperPoses[i].serialize(data, cursor);
			mDefenderPoses[i].serialize(data, cursor);
		}

		return data;
	}

	int mReplayVersion;

	usePlayerReplayData mUserPlayerData;

	std::wstring mTeamName;

	int mShotPowerStars;
	int mSwerveStars;
	int mPokerFaceStars;

	int mKeeperSizeStars;
	int mKeeperSpeedStars;
	int mKeeperAnticipitationStars;

	int mOnlineMedals;

	vec3 mBallPoses[5];
	vec3 mKeeperPoses[5];
	vec3 mDefenderPoses[5];
};

class shotConfirmNetworkInfo : public networkMessage
{
public:
	shotConfirmNetworkInfo()
	{
		mMessageType = 3;
		mSize = sizeof(int) * 3 + sizeof(float) * 4;
	}

	virtual void deserialize(unsigned char* data)
	{
		size_t c = 8;
		size_t* cursor = &c;

		mMessageType = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

		mSize = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
		
		memcpy(&mScore, &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&mShootIndex, &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&mLeftFoot, &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&mSignYawAngle, &data[(*cursor)], sizeof(float));
		(*cursor) += sizeof(float);

		memcpy(&mAimOffsetX, &data[(*cursor)], sizeof(float));
		(*cursor) += sizeof(float);

		memcpy(&mAimOffsetY, &data[(*cursor)], sizeof(float));
		(*cursor) += sizeof(float);

		memcpy(&mShotPowerPercent, &data[(*cursor)], sizeof(float));
		(*cursor) += sizeof(float);

	}

	virtual unsigned char* serialize()
	{
		unsigned char* data = new unsigned char[8 + mSize];

		size_t c = 8;
		size_t* cursor = &c;

		data[0] = (mMessageType >> 24) & 0xFF;
		data[1] = (mMessageType >> 16) & 0xFF;
		data[2] = (mMessageType >> 8) & 0xFF;
		data[3] = mMessageType & 0xFF;

		data[4] = (mSize >> 24) & 0xFF;
		data[5] = (mSize >> 16) & 0xFF;
		data[6] = (mSize >> 8) & 0xFF;
		data[7] = mSize & 0xFF;
		
		memcpy(&data[(*cursor)], &mScore, sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&data[(*cursor)], &mShootIndex, sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&data[(*cursor)], &mLeftFoot, sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&data[(*cursor)], &mSignYawAngle, sizeof(float));
		(*cursor) += sizeof(float);

		memcpy(&data[(*cursor)], &mAimOffsetX, sizeof(float));
		(*cursor) += sizeof(float);

		memcpy(&data[(*cursor)], &mAimOffsetY, sizeof(float));
		(*cursor) += sizeof(float);

		memcpy(&data[(*cursor)], &mShotPowerPercent, sizeof(float));
		(*cursor) += sizeof(float);

		return data;
	}

	int mScore;
	int mShootIndex;
	int mLeftFoot;

	float mSignYawAngle;
	float mAimOffsetX;
	float mAimOffsetY;
	float mShotPowerPercent;
};

class gameModeManager 
{
	
public:


	gameModeManager();

	void update();
	
	float mWaitTimer;
	
	float mLightenTimer;
	
	int mGoalCount;

	int mRivalGoalCount;
	
	bool mLightenScreen;

	float mTutorialTimer;
	float mPreTutorialTimer;

	
};
