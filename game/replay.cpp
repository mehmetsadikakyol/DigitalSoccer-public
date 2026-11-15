#include "soccerField.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"
#include "replay.h"

replayData::replayData()
{
	mShotEndResult = UnknownResult;
	mShotEndRegion = UnknownRegion;
}

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t teamReplayData::getSerializedSize()
{
	return (ivec3::getSerializedSize() * 7 + sizeof(int) * 3);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void teamReplayData::serialize(unsigned char *data, size_t* cursor)
{
	memcpy(&data[(*cursor)], &mShirtType, sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&data[(*cursor)], &mShortType, sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&data[(*cursor)], &mSockType, sizeof(int));
	(*cursor) += sizeof(int);
	
	mShirtColor1.serialize(data, cursor);
	mShirtColor2.serialize(data, cursor);
	mShirtColor3.serialize(data, cursor);
	mShortColor1.serialize(data, cursor);
	mShortColor2.serialize(data, cursor);
	mSockColor1.serialize(data, cursor);
	mSockColor2.serialize(data, cursor);
				

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void teamReplayData::deserialize(unsigned char *data, size_t* cursor)
{
	memcpy(&mShirtType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&mShortType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&mSockType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	mShirtColor1.deserialize(data, cursor);
	mShirtColor2.deserialize(data, cursor);
	mShirtColor3.deserialize(data, cursor);
	mShortColor1.deserialize(data, cursor);
	mShortColor2.deserialize(data, cursor);
	mSockColor1.deserialize(data, cursor);
	mSockColor2.deserialize(data, cursor);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t playerReplayData::getSerializedSize()
{
	return (teamReplayData::getSerializedSize() + ivec3::getSerializedSize() + sizeof(int) * 3);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void playerReplayData::serialize(unsigned char *data, size_t* cursor)
{
	teamReplayData::serialize(data, cursor);

	memcpy(&data[(*cursor)], &mSkinType, sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&data[(*cursor)], &mHairType, sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&data[(*cursor)], &mShoeType, sizeof(int));
	(*cursor) += sizeof(int);
	
	mHairColor1.serialize(data, cursor);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void playerReplayData::deserialize(unsigned char *data, size_t* cursor)
{
	teamReplayData::deserialize(data, cursor);

	memcpy(&mSkinType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&mHairType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&mShoeType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	mHairColor1.deserialize(data, cursor);

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t usePlayerReplayData::getSerializedSize()
{
	return (playerReplayData::getSerializedSize() + sizeof(int) * 3 + sizeof(char) * 4 + sizeof(wchar_t) * mPlayerNickName.length());
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void usePlayerReplayData::serialize(unsigned char *data, size_t* cursor)
{
	playerReplayData::serialize(data, cursor);

	memcpy(&data[(*cursor)], &mPlayerShirtNumber, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mBallType, sizeof(int));
	(*cursor) += sizeof(int);


	for(int i = 0; i < 2; i++)
    {
        char c = mCountry[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char);       
    }

	for(int i = 0; i < 2; i++)
    {
        char c = mRivalCountry[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char);       
    }

	int size = mPlayerNickName.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c = mPlayerNickName[i];		
		memcpy(&data[(*cursor)], &c, sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);       
    }
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void usePlayerReplayData::deserialize(unsigned char *data, size_t* cursor)
{
	mPlayerNickName = L"";
	mCountry = "";
	mRivalCountry = "";

	playerReplayData::deserialize(data, cursor);

	memcpy(&mPlayerShirtNumber, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mBallType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	
	for(int i = 0; i < 2; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mCountry += c;
    }

	for(int i = 0; i < 2; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mRivalCountry += c;
    }

	int size;
    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c;		
		memcpy(&c, &data[(*cursor)], sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);  
		mPlayerNickName += c;
    }
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t replayRawData::getSerializedSize()
{
	return (mUserPlayerData.getSerializedSize() +
		mGoalKeeperReplayData.getSerializedSize() +
		mDefenderReplayData.getSerializedSize() +
		vec3::getSerializedSize() * 2 + 
		sizeof(int) * 11 +
		sizeof(float) * 5 +
		mNumberOfDefenders * (sizeof(int) * 3 + sizeof(float) + vec3::getSerializedSize() + ivec3::getSerializedSize()));
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void replayRawData::serialize(unsigned char *data, size_t* cursor)
{

	memcpy(&data[(*cursor)], &mVersion, sizeof(int));
	(*cursor) += sizeof(int);
	
	mUserPlayerData.serialize(data, cursor);

	mGoalKeeperReplayData.serialize(data, cursor);

	mDefenderReplayData.serialize(data, cursor);

	memcpy(&data[(*cursor)], &mScore, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mNumberOfDefenders, sizeof(int));
	(*cursor) += sizeof(int);

	for (int i = 0; i < mNumberOfDefenders; i++)
	{
		memcpy(&data[(*cursor)], &mSkinTypes[i], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&data[(*cursor)], &mHairTypes[i], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&data[(*cursor)], &mShoeTypes[i], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&data[(*cursor)], &mDefenderSizes[i], sizeof(float));
		(*cursor) += sizeof(float);

		mHairColors1[i].serialize(data, cursor);

		mDefenderPoses[i].serialize(data, cursor);
	}

	memcpy(&data[(*cursor)], &mGoalKeeperSize, sizeof(float));
	(*cursor) += sizeof(float);
	
	mBallPos.serialize(data, cursor);
	mGoalKeeperPos.serialize(data, cursor);

	memcpy(&data[(*cursor)], &mLeftFoot, sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&data[(*cursor)], &mShootType, sizeof(int));
	(*cursor) += sizeof(int);	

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

	memcpy(&data[(*cursor)], &mSignYawAngle, sizeof(float));
	(*cursor) += sizeof(float);

	memcpy(&data[(*cursor)], &mAimOffsetX, sizeof(float));
	(*cursor) += sizeof(float);

	memcpy(&data[(*cursor)], &mAimOffsetY, sizeof(float));
	(*cursor) += sizeof(float);

	memcpy(&data[(*cursor)], &mShotPowerPercent, sizeof(float));
	(*cursor) += sizeof(float);

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void replayRawData::deserialize(unsigned char *data, size_t* cursor)
{	
	memcpy(&mVersion, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	mUserPlayerData.deserialize(data, cursor);

	mGoalKeeperReplayData.deserialize(data, cursor);

	mDefenderReplayData.deserialize(data, cursor);

	memcpy(&mScore, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mNumberOfDefenders, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	for (int i = 0; i < mNumberOfDefenders; i++)
	{
		memcpy(&mSkinTypes[i], &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&mHairTypes[i], &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&mShoeTypes[i], &data[(*cursor)], sizeof(int));
		(*cursor) += sizeof(int);

		memcpy(&mDefenderSizes[i], &data[(*cursor)], sizeof(float));
		(*cursor) += sizeof(float);
				
		mHairColors1[i].deserialize(data, cursor);

		mDefenderPoses[i].deserialize(data, cursor);
	}

	memcpy(&mGoalKeeperSize, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);
				
	mBallPos.deserialize(data, cursor);

	mGoalKeeperPos.deserialize(data, cursor);

	memcpy(&mLeftFoot, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

	memcpy(&mShootType, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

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

	memcpy(&mSignYawAngle, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);

	memcpy(&mAimOffsetX, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);

	memcpy(&mAimOffsetY, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);

	memcpy(&mShotPowerPercent, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);

}