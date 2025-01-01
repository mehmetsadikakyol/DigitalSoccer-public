
#include "soccerField.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"
#include "defender.h"

defender::defender()
{

	for (int j = 0; j < MAXDEFENDERS; j ++)
	{
		mSizes[j] = 1.0f;
		mHairColors[j].set(255,255,255);
		mHairTypes[j] = 0;
		mSkinTypes[j] = 0;
		mShoeTypes[j] = 0;
	}


	mPlayerType = DefenderPlayer;
}

void defender::calculateAngles(vec3 ballPos)
{

	mAngleList.clear();

	mAngleOffsetList.clear();

	mAngleOffsetPassedList.clear();

	for (int i = 0; i < mNumberOfDefenders; i++)
	{
		float angle = atan2(mPosList[i].x - ballPos.x, mPosList[i].z - ballPos.z);

		mAngleList.push_back(-angle);

		mAngleOffsetList.push_back(0.0f);

		mAngleOffsetPassedList.push_back(false);
	}
}

void defender::update(int defIndex)
{


	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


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

		if(first > app->mShotCalculator->mReplayData->mDefenderAnimationIdList[defIndex].size() - 1)
			first = app->mShotCalculator->mReplayData->mDefenderAnimationIdList[defIndex].size() - 1;

		if(second > app->mShotCalculator->mReplayData->mDefenderAnimationIdList[defIndex].size() - 1)
			second = app->mShotCalculator->mReplayData->mDefenderAnimationIdList[defIndex].size() - 1;

		if (t < 0.5)
			index = first;
		else
			index = second;




		mPosList[defIndex] = app->mShotCalculator->mReplayData->mDefenderPosList[defIndex][0];

		mActiveAnimationStates[defIndex] = transformable::PAUSE;
		mActiveAnimations[defIndex] = app->mShotCalculator->mReplayData->mDefenderAnimationIdList[defIndex][index];
		mAnimationTimes[defIndex] = app->mShotCalculator->mReplayData->mDefenderAnimationTimeList[defIndex][index];

	}



	if (app->mBall->mCurrentBallPos.z < mPosList[defIndex].z + 2.0 && !mAngleOffsetPassedList[defIndex])
	{
		/*float angleOffset = -atan2(mPosList[defIndex].x - app->mBall->mCurrentBallPos.x, mPosList[defIndex].z - app->mBall->mCurrentBallPos.z); 
		angleOffset -= mAngleList[defIndex];
		if(angleOffset < -0.7f)
			angleOffset = -0.7f;
		if(angleOffset > 0.7f)
			angleOffset = 0.7f;

		if (angleOffset  > mAngleOffsetList[defIndex]  + 1.2f * engine::getInstance()->mRenderer->mDeltaTime)
			angleOffset = mAngleOffsetList[defIndex]  + 1.2f * engine::getInstance()->mRenderer->mDeltaTime;

		if (angleOffset  < mAngleOffsetList[defIndex] - 1.2f * engine::getInstance()->mRenderer->mDeltaTime)
			angleOffset = mAngleOffsetList[defIndex]  - 1.2f * engine::getInstance()->mRenderer->mDeltaTime;


		float addepsilon = 0.005f;

		if (angleOffset > mAngleOffsetList[defIndex] + addepsilon)
			mAngleOffsetList[defIndex] += addepsilon;
		if (angleOffset < mAngleOffsetList[defIndex] - addepsilon)
			mAngleOffsetList[defIndex] -= addepsilon;*/
	}
	else
	{
		mAngleOffsetPassedList[defIndex] = true;
	}

	matrix mat;
	mat.rotateY(mAngleList[defIndex] + mAngleOffsetList[defIndex]);


	mat.m[12] = mPosList[defIndex].x;
	mat.m[13] = mPosList[defIndex].y;
	mat.m[14] = mPosList[defIndex].z;

	mat.m[0] *= mSizes[defIndex];
	mat.m[1] *= mSizes[defIndex];
	mat.m[2] *= mSizes[defIndex];
	mat.m[4] *= mSizes[defIndex];
	mat.m[5] *= mSizes[defIndex];
	mat.m[6] *= mSizes[defIndex];
	mat.m[8] *= mSizes[defIndex];
	mat.m[9] *= mSizes[defIndex];
	mat.m[10] *= mSizes[defIndex];

	mCurrentTransforms[defIndex] = mat;
	
}

void defender::renderShadow(int defIndex)
{
	mCurrentTransform = mCurrentTransforms[defIndex];
	mActiveAnimationState =	mActiveAnimationStates[defIndex];
	mActiveAnimation = mActiveAnimations[defIndex];
	mAnimationTime = mAnimationTimes[defIndex];

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	app->mPlayerGraphics->renderShadow(this, defIndex);
	
} 

void defender::render(int defIndex)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	
	if (app->mGameMode == footballCraftApp::OnlineMode)
	{
		if (app->mUserPlayerTurn)
		{
			int tempAnState = app->mMultiPlayer->mActiveAnimationState;
			int tempAn = app->mMultiPlayer->mActiveAnimation;
			float tempAnTime = app->mMultiPlayer->mAnimationTime;
			matrix temptrans = app->mMultiPlayer->mCurrentTransform;

			app->mMultiPlayer->mActiveAnimationState =	mActiveAnimationStates[defIndex];
			app->mMultiPlayer->mActiveAnimation = mActiveAnimations[defIndex];
			app->mMultiPlayer->mAnimationTime = mAnimationTimes[defIndex];
			app->mMultiPlayer->mCurrentTransform = mCurrentTransforms[defIndex];

			app->mPlayerGraphics->render(app->mMultiPlayer);

			mAnimationTimes[defIndex] = app->mMultiPlayer->mAnimationTime;

			app->mMultiPlayer->mActiveAnimationState = tempAnState;
			app->mMultiPlayer->mActiveAnimation = tempAn;
			app->mMultiPlayer->mAnimationTime = tempAnTime;
			app->mMultiPlayer->mCurrentTransform = temptrans;
		}
		else
		{
			int tempAnState = app->mPlayer->mActiveAnimationState;
			int tempAn = app->mPlayer->mActiveAnimation;
			float tempAnTime = app->mPlayer->mAnimationTime;
			matrix temptrans = app->mPlayer->mCurrentTransform;

			app->mPlayer->mActiveAnimationState =	mActiveAnimationStates[defIndex];
			app->mPlayer->mActiveAnimation = mActiveAnimations[defIndex];
			app->mPlayer->mAnimationTime = mAnimationTimes[defIndex];
			app->mPlayer->mCurrentTransform = mCurrentTransforms[defIndex];

			app->mPlayerGraphics->render(app->mPlayer);

			mAnimationTimes[defIndex] = app->mPlayer->mAnimationTime;

			app->mPlayer->mActiveAnimationState = tempAnState;
			app->mPlayer->mActiveAnimation = tempAn;
			app->mPlayer->mAnimationTime = tempAnTime;
			app->mPlayer->mCurrentTransform = temptrans;
		}

	}
	else
	{
		mActiveAnimationState =	mActiveAnimationStates[defIndex];
		mActiveAnimation = mActiveAnimations[defIndex];
		mAnimationTime = mAnimationTimes[defIndex];

		mCurrentTransform = mCurrentTransforms[defIndex];

		mHairColor1 = mHairColors[defIndex];
		
		mShoeType = mShoeTypes[defIndex];
		mHairType = mHairTypes[defIndex];
		mSkinType = mSkinTypes[defIndex];
	
		//app->mPlayerGraphics->mPlayerPhyModel->getMesh(0)->mAnimationSpeed = 1.0f;

		app->mPlayerGraphics->render(this);

		mAnimationTimes[defIndex] = mAnimationTime;
	}
}

void defender::load()
{
	return;

}