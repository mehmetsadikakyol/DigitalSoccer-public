
#include "soccerField.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"
#include "../msA/Graphics/shaderDB.h"

goalKeeper::goalKeeper()
{


	mTeamName = "Reptiles";
	mPos.set(0.0, 0.0, 54.0);

	mAngle = 0.0f;

	mSize = 1.25f;		   // min 1 - max 1.25
	mSpeed = 1.0f;		   // min 1 - max 1.5 ?


	mInterpolateAnimationId = 0;
	mInterpolateIndexId = -1;
	mPreIndex = 0;

	mPlayerType = GoalKeeper;
}

void goalKeeper::update()
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	float interpolateMax = 25.0f / mSpeed;

	if (app->mActionAnimStarted || app->mGameStatus == footballCraftApp::ShotStartedStatus || app->mGameStatus == footballCraftApp::ReplayStartedStatus)
	{

		float fromplayer = app->mPlayer->mAnimationTime + 17.5f;
		if (app->mPlayer->mActiveAnimation == PlayerMoveBack)
			fromplayer =  app->mPlayer->mAnimationTime - (app->mPlayer->mPreAnimationLenght - 17.5) - app->mPlayer->mPreAnimationStartOffset;


		if (fromplayer >= 30.0f || app->mPlayer->mPlayerDone)
			fromplayer = 30.0f;

		float index = app->mShotLifeTime * 100.0f + (fromplayer / 30.0f) * 100.0f;


		int first = (int)index;
		float t = (index - (float) first);
		int second = (first + 1) ;


		if(first > app->mShotCalculator->mReplayData->mGoalKeeperAnimationIdList.size() - 1)
			first = app->mShotCalculator->mReplayData->mGoalKeeperAnimationIdList.size() - 1;

		if(second > app->mShotCalculator->mReplayData->mGoalKeeperAnimationIdList.size() - 1)
			second = app->mShotCalculator->mReplayData->mGoalKeeperAnimationIdList.size() - 1;

		if (t < 0.5)
			index = first;
		else
			index = second;




		int sid = app->mShotCalculator->mReplayData->mGoalKeeperAnimationIdList[index];
		if ((mFid == GoalKeeperSaveDown || mFid == GoalKeeperSaveUp || 
			mFid == GoalKeeperSaveLeftUp || mFid == GoalKeeperSaveRightUp || 
			mFid == GoalKeeperSaveLeftDown || mFid == GoalKeeperSaveRightDown || 
			mFid == GoalKeeperSaveLeftMiddle || mFid == GoalKeeperSaveRightMiddle ||
			mFid == GoalKeeperSaveBlock) && sid == 0 && mInterpolateIndexId == -1)
		{ 
			mInterpolateAnimationId = mFid;
			mInterpolateIndexId = mPreIndex;
			mInterpolateCount = 0;

		}

		if (mInterpolateIndexId == -1)
		{
			mSecondAnimation = -1;

			mPreIndex = index;
			mFid = app->mShotCalculator->mReplayData->mGoalKeeperAnimationIdList[index];
			mPos = app->mShotCalculator->mReplayData->mGoalKeeperPosList[index];

			mActiveAnimationState = transformable::PAUSE;
			mActiveAnimation = app->mShotCalculator->mReplayData->mGoalKeeperAnimationIdList[index];
			mAnimationTime = app->mShotCalculator->mReplayData->mGoalKeeperAnimationTimeList[index];
		}
		else
		{
			int maxintp = interpolateMax;
			mInterpolateCount = second - mInterpolateIndexId;
			if(mInterpolateCount > maxintp)
				mInterpolateCount = maxintp;
			float ratio = (float)mInterpolateCount / (float)maxintp;

			//LOGE("interoplating animation: %i ,   int count: %i.", mInterpolateAnimationId, mInterpolateCount);

			mPos = app->mShotCalculator->mReplayData->mGoalKeeperPosList[mInterpolateIndexId] * (1.0f - ratio) + app->mShotCalculator->mReplayData->mGoalKeeperPosList[second] * ratio;

			mActiveAnimationState = transformable::PAUSE;
			mActiveAnimation = mInterpolateAnimationId;			
			mSecondAnimation = 0;
			mAnimationRatio = ratio;

			if(mInterpolateCount == maxintp)
			{
				mInterpolateIndexId = -1;
				mFid = 0;
				mActiveAnimation = 0;
				mSecondAnimation = -1;
			}

		}
	}




	matrix mat;

	mat.rotateY(mAngle);

	mat.m[12] = mPos.x;
	mat.m[13] = mPos.y;
	mat.m[14] = mPos.z;

	float basescale = 1.06f;
	mat.m[0] *=  mSize * basescale;
	mat.m[1] *=  mSize * basescale;
	mat.m[2] *=  mSize * basescale;
	mat.m[4] *=  mSize * basescale;
	mat.m[5] *=  mSize * basescale;
	mat.m[6] *=  mSize * basescale;
	mat.m[8] *=  mSize * basescale;
	mat.m[9] *=  mSize * basescale;
	mat.m[10] *=  mSize * basescale;

	
	if( mActiveAnimation== GoalKeeperSaveLeftMiddle ||
		mActiveAnimation== GoalKeeperSaveRightMiddle)
	{
		float angle = 31.0f;
	
		matrix matrot;
		if (mActiveAnimation == GoalKeeperSaveRightMiddle)
			matrot.rotateY(mathUtil::degreesToRadians(-angle));
		else
			matrot.rotateY(mathUtil::degreesToRadians(angle));

		mat = mat * matrot;
	}
	else if( mActiveAnimation== GoalKeeperSaveLeftDown ||
		mActiveAnimation== GoalKeeperSaveRightDown)
	{
		float angle = 8.0f;
	
		matrix matrot;
		if (mActiveAnimation == GoalKeeperSaveRightDown)
			matrot.rotateY(mathUtil::degreesToRadians(-angle));
		else
			matrot.rotateY(mathUtil::degreesToRadians(angle));

		mat = mat * matrot;
	}
	else if( mActiveAnimation== GoalKeeperSaveLeftUp ||
		mActiveAnimation== GoalKeeperSaveRightUp)
	{
		float angle = 12.5f;
	
		matrix matrot;
		if (mActiveAnimation == GoalKeeperSaveRightUp)
			matrot.rotateY(mathUtil::degreesToRadians(-angle));
		else
			matrot.rotateY(mathUtil::degreesToRadians(angle));

		mat = mat * matrot;

		float time = mAnimationTime;
		float offset = 0.0f;
		if (time > 23.0f && time < 28.0f)
			offset = ((time - 23.0f) / 5.0f) * 0.3f * mSize;
		else if (time >= 28.0f && time <= 30.0f)
			offset = 0.3f * mSize;
		else if (time > 30.0f && time < 35.0f)
			offset = ((5.0f - (time - 30.0f)) / 5.0f) * 0.3f * mSize;
		mat.m[13] = offset;
	}


	mCurrentTransform = mat;
}

void goalKeeper::render()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	app->mPlayerGraphics->render(this);
}

void goalKeeper::renderShadow()
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	app->mPlayerGraphics->renderShadow(this);

} 

void goalKeeper::load()
{

	
}
