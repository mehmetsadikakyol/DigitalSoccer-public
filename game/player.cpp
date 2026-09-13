
#include "player.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Graphics/shaderDB.h"
#include "footballCraftApp.h"


player::player()
{
	mNickName = L"Player";
	mShirtNumber = 11;

	mPlayerType = UserPlayer;

	mPreAnimationLenght = 23.5;
	mPreAnimationStartOffset = 25.0f;
	
}

void player::getPropertiesFromProfile()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	mShortColor1 = app->mProfile->mPriShortColor;
	mShortColor2 = app->mProfile->mSecShortColor;
	mShirtColor1 = app->mProfile->mPriShirtColor;
	mShirtColor2 = app->mProfile->mSecShirtColor;
	mShirtColor3 = app->mProfile->mThiShirtColor;
	mSockColor1 = app->mProfile->mPriSockColor;
	mSockColor2 = app->mProfile->mSecSockColor;
	mHairColor1 = app->mProfile->mHairColor;
	
	mShirtType = app->mProfile->mShirtType;
	mShortType = app->mProfile->mShortType;
	mSockType = app->mProfile->mSockType;
	mSkinType = app->mProfile->mSkinType;
	mHairType = app->mProfile->mHairType;
	mShoeType = app->mProfile->mShoeType;
	mBallType = app->mProfile->mBallType;

	// todo : eger baskasinin replayin gelen bir istekse texture creation request yapilmali
	if (mShirtNumber != app->mProfile->mShirtNumber ||
		mNickName.compare(app->mProfile->mNickName) != 0)
	app->mNickNameEditTextCheckRequest = 1;

	mNickName = app->mProfile->mNickName;
	mShirtNumber = app->mProfile->mShirtNumber;

}

void player::update()
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	float ratio = (float)((float)engine::getInstance()->mRenderer->mWidth / (float)engine::getInstance()->mRenderer->mHeight) ;



	if (app->mGameStatus == footballCraftApp::MenuStatus)
	{

		matrix mat;
		mat.rotateY(mathUtil::degreesToRadians(20));
		mat.m[12] = 0.0f;
		mat.m[13] = 0.0f;
		mat.m[14] = 0.0f;

		mCurrentTransform = mat;		
	}


	

	if (mActiveAnimation == PlayerMoveBack && mActiveAnimationState == transformable::PLAY && (mPreAnimationLenght <= 17.5f || (mPreAnimationLenght > 17.5f && mPreAnimationLenght - app->mActionStartOffset <= 17.5f)))
	{
		app->mActionAnimStarted = true;
	}

	if (app->mActionStartOffset < mPreAnimationLenght && mActiveAnimation == PlayerMoveBack)
	{
		mPlayerDone = false;
		app->mActionStartOffset += renderer::getInstance()->mDeltaTime * 30.0f;
	}
	else if (mActiveAnimation == PlayerMoveBack && !mPlayerDone)
	{
		if (app->mShotCalculator->mReplayData->mReplayRawData.mLeftFoot == 0)
			mActiveAnimation = PlayerKickRight;
		else
			mActiveAnimation = PlayerKickLeft;
		mAnimationTime = 0.0f;

		mCurrentTransform = app->calculatePlayerShootOffsetTransform();
	}

	if ( app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1250 && app->mGameStatus == footballCraftApp::ShotConfirmedStatus )
	{		

		float offset = app->mPlayer->mAnimationTime + 17.5f;
		if (app->mPlayer->mActiveAnimation == PlayerMoveBack)
			offset =  app->mPlayer->mAnimationTime - (app->mPlayer->mPreAnimationLenght - 17.5) - mPreAnimationStartOffset;


		if (offset > 30.0) 
		{
			offset = 30.0;
		}
		offset /= 30.0;

		offset = 0.35 - offset * 0.35;
	
		float angle = atan2(app->mBall->mBallPos.x, (app->mSoccerField->mSoccerFieldLenght / 2.0f) - app->mBall->mBallPos.z);


		//fov 14.0
		engine::getInstance()->mRenderer->mScene->getCamera()->changeProjectionMatrix(30.0f, engine::getInstance()->mRenderer->mRatio, 1.0f, 250.0f);

		vec3 from, to, up;
		from.x =  app->mBall->mBallPos.x + sin(angle) * 8.0f;
		from.y =  2.1f - offset;
		from.z =  app->mBall->mBallPos.z - cos(angle) * 8.0f;

		to.x =  app->mBall->mBallPos.x;
		to.y =  1.4f - offset;
		to.z =  app->mBall->mBallPos.z;

		engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,			
			to.x, to.y, to.z,
			0,1,0);
	}
	//topa vurma baslangici
	if ((mActiveAnimation == PlayerKickRight || mActiveAnimation == PlayerKickLeft) && mAnimationTime > 12.5f && mActiveAnimationState== transformable::PLAY)
	{

		mShotStartAngle = atan2(app->mBall->mBallPos.x, (app->mSoccerField->mSoccerFieldLenght / 2.0f) - app->mBall->mBallPos.z);

		if (app->mGameStatus == footballCraftApp::ShotConfirmedStatus)
		{
			app->mGameStatus = footballCraftApp::ShotStartedStatus;
			engine::getInstance()->mSoundManager->playSound(2);
		}
		else if (app->mGameStatus == footballCraftApp::ReplayStatus)
		{
			app->mGameStatus = footballCraftApp::ReplayStartedStatus;
			engine::getInstance()->mSoundManager->playSound(2);
		}
	}

	if ((mActiveAnimation == PlayerKickRight || mActiveAnimation == PlayerKickLeft) && mAnimationTime >= 38.9f)
	{
		mPlayerDone = true;
		mActiveAnimation = PlayerIdle2;
		mAnimationTime = 0.0f;
		mActiveAnimationState = transformable::PLAY;


		matrix matPlayer;
		float totalAngle = -3.14f + mShotStartAngle - app->mShotCalculator->mReplayData->mReplayRawData.mSignYawAngle * 0.017;
		matPlayer.rotateY(totalAngle);

		vec3 hitoffset(-0.14f, 0.0f, -2.9f);
		if (app->mShotCalculator->mReplayData->mReplayRawData.mLeftFoot == 1)
			hitoffset.set(-0.14f, 0.0f, -2.9f);

		hitoffset = mathUtil::transformVec3(hitoffset, matPlayer);

		mCurrentTransform.m[12] += hitoffset.x;	
		mCurrentTransform.m[14] += hitoffset.z;
	}
}

void player::render()
{
	
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (app->mGameStatus == footballCraftApp::ShotDecideStatus)
		return;

	if (app->mGameMode == footballCraftApp::OnlineMode && app->mGameStatus != footballCraftApp::MenuStatus)
	{
		if (app->mUserPlayerTurn)
		{
			app->mPlayerGraphics->render(this);
		}
		else
		{
			int tempAnState = app->mMultiPlayer->mActiveAnimationState;
			int tempAn = app->mMultiPlayer->mActiveAnimation;
			float tempAnTime = app->mMultiPlayer->mAnimationTime;
			matrix temptrans = app->mMultiPlayer->mCurrentTransform;

			app->mMultiPlayer->mActiveAnimationState = app->mPlayer->mActiveAnimationState;
			app->mMultiPlayer->mActiveAnimation = app->mPlayer->mActiveAnimation;
			app->mMultiPlayer->mAnimationTime = app->mPlayer->mAnimationTime;
			app->mMultiPlayer->mCurrentTransform = app->mPlayer->mCurrentTransform;

			app->mPlayerGraphics->render(app->mMultiPlayer);

			mAnimationTime = app->mMultiPlayer->mAnimationTime;

			app->mMultiPlayer->mActiveAnimationState = tempAnState;
			app->mMultiPlayer->mActiveAnimation = tempAn;
			app->mMultiPlayer->mAnimationTime = tempAnTime;
			app->mMultiPlayer->mCurrentTransform = temptrans;
		}

	}
	else
	{
		app->mPlayerGraphics->render(this);
	}
}

void player::renderShadow()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	if (app->mGameStatus == footballCraftApp::ShotDecideStatus)
		return;

	app->mPlayerGraphics->renderShadow(this);
} 

void player::load()
{
	getPropertiesFromProfile();
}
