#include "soccerField.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"
#include "stage.h"

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t stageRawData::getSerializedSize()
{
	return (mGoalKeeperReplayData.getSerializedSize() +
		mDefenderReplayData.getSerializedSize() +
		+ sizeof(char) * 2 + sizeof(wchar_t) * mTeamName.length() +
		vec3::getSerializedSize() * (2 + mNumberOfDefenders) * MAXSHOOTS +
		sizeof(int) * (13 + mNumberOfDefenders * 3) +
		sizeof(float) * (1 + mNumberOfDefenders) +
		ivec3::getSerializedSize() * mNumberOfDefenders);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void stageRawData::serialize(unsigned char *data, size_t* cursor)
{	

	mGoalKeeperReplayData.serialize(data, cursor);

	mDefenderReplayData.serialize(data, cursor);

	for(int i = 0; i < 2; i++)
    {
        char c = mCountry[i];		
		memcpy(&data[(*cursor)], &c, sizeof(char));
		(*cursor) += sizeof(char);       
    }

	int size = mTeamName.length();
    memcpy(&data[(*cursor)], &size, sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c = mTeamName[i];		
		memcpy(&data[(*cursor)], &c, sizeof(wchar_t));
		(*cursor) += sizeof(wchar_t);       
    }
	
	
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

		for (int j = 0; j < MAXSHOOTS; j++)
		{
			mDefenderPoses[i][j].serialize(data, cursor);
		}
		
	}

	memcpy(&data[(*cursor)], &mGoalKeeperSize, sizeof(float));
	(*cursor) += sizeof(float);

	for (int j = 0; j < MAXSHOOTS; j++)
	{
		mBallPos[j].serialize(data, cursor);
		mGoalKeeperPos[j].serialize(data, cursor);

		memcpy(&data[(*cursor)], &mShootType[j], sizeof(int));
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

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void stageRawData::deserialize(unsigned char *data, size_t* cursor)
{
	mTeamName = L"";
	mCountry = "";
	
	mGoalKeeperReplayData.deserialize(data, cursor);
	mDefenderReplayData.deserialize(data, cursor);
	
	for(int i = 0; i < 2; i++)
    {
        char c;		
		memcpy(&c, &data[(*cursor)], sizeof(char));
		(*cursor) += sizeof(char);  
		mCountry += c;
    }

	int size;
    memcpy(&size, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

    for(int i = 0; i < size; i++)
    {
        wchar_t c;		
		//memcpy(&c, &data[(*cursor)], sizeof(wchar_t));
		//(*cursor) += sizeof(wchar_t);
		// data created in windows and never will created on unix
		memcpy(&c, &data[(*cursor)], sizeof(char) * 2);
		(*cursor) += sizeof(char) * 2;
		mTeamName += c;
    }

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
		
		for (int j = 0; j < MAXSHOOTS; j++)
		{
			mDefenderPoses[i][j].deserialize(data, cursor);
		}
	} 

	memcpy(&mGoalKeeperSize, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);

	for (int j = 0; j < MAXSHOOTS; j++)
	{
		mBallPos[j].deserialize(data, cursor);
		mGoalKeeperPos[j].deserialize(data, cursor);

		memcpy(&mShootType[j], &data[(*cursor)], sizeof(int));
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

}
