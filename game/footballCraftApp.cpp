
#include "footballCraftApp.h"
#include "localization.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Graphics/shaderDB.h"
#include "../msA/Physics/collisionTester.h"
#include "../msA/Util/profileRepository.h"
#include "../msA/Util/stringUtil.h"
#include <string.h>
#include <stdio.h>
#include <sstream>
#include "maps.h"

#define REPLAY_VERSION 1

footballCraftApp::footballCraftApp()
{

	srand(time(NULL));

	mMenuYaw = 270.0f;
	mMenuPitch = 15.0f;
	mStopReplayWanted = false;
	mReplayStoppedByUser = false;
	mSurfaceDirty = false;
	mColorsChosen = false;
	mSkinColorsChosen = false;
	mNickTextureDirty = true;
	mNickTextureBufferSize = 0;
	mNickTextureBuffer = NULL;
	mRivalNickTextureBuffer = NULL;
	mRivalNickTextureBufferSize = 0;
	mInitReason = 0;
	mExitMatchWanted = 0;
	mMenuWanted = -1;
	mLoadingPercent = 0;
	mPauseScreenFactor = 1.0;
	mRemainingShoots = 3;
	mSurvivalGoalCount = 0;
	mParticipantMode = ParticipantModeAuto;
	mMultiplayerCurrentShotIndex = 0;
	mUserPlayerTurn = true;
	mShootConnectionWaitTimer = 10.0f;
	mRivalLeaved = false;
	mAutoMatchTimer = 0.0f;
	mReplayIniting = false;
	mGameStatus = NoStatus;
	mPlayedLastLevel = false;
	mStrikesInARow = 0;
	mGoalsInARow = 0;
	mUsePhoto = true;
	mShowAds = true;

    mAdShowFrequency = 2;

	mAdShowCounter = 0;
	mSnapShotReplay = 0;
	mMenuAutoRotateTimer = 0.0f;

	mLoadType = GameLoading;

	mSignedIn = 0;

	reqExit = 0;
	reqHandleInvites = 0;
	reqInvite = 0;
	reqDisconnect = 0;
	reqSignOperation = 0;
	reqAutoMatch = 0;
	reqHighScores = 0;
	reqCheckAchivements = 0;


	reqInAppProduct = 0;
	reqLikePages = 0;
	reqWatchVideo = 0;
	reqMoreapps = 0;
	reqBanner = 0;
	reqInterstitial = 0;
	mNickNameEditTextCheckRequest = 0;
	mNickNameEditTextVisibilityRequest = 0;
	mTeamNameEditTextVisibilityRequest = 0;
	statusDataReady = 0;

	mEngine = engine::getInstance();
	mEngine->mGame = this;

	mSavePath = profileRepository::getSavePath();

	mProfile = new profile();

	LOGE("begin pro");
	if (!mProfile->loadProfile())
	{
		mProfile->createProfile();
		LOGE("empty profile created");
	}
	mProfile->loadHighScores();
	LOGE("end pro");

	if (mProfile->mSound == 0)
	{
		engine::getInstance()->mSoundManager->setEnabled(false);
	}

	/////////////////////////////////////////////////
	//mProfile->mGold = 54 * 12500;
	//mProfile->mLastPlayedStageNumber = mProfile->mUnlockedStageNumber = 0;
	//mProfile->mShotPowerStars = 25;
	//mProfile->mSwerveStars = 5;
	//mProfile->mPokerFaceStars = 25;
	//mProfile->mTeamName = L"Liverpool";
	//mProfile->mCountry = "GB";
	//mProfile->mKeeperSizeStars = 1;
	//mProfile->mKeeperSpeedStars = 1;
	//mProfile->mKeeperAnticipitationStars = 1;
	/////////////////////////////////////////////////
	loadSoundResources();


	mGui = new gui();
	mGui->load();

	mSoccerField = new soccerField();

	mBall = new ball();

	mShotInputs = new shotInputs();

	mGoalKeeper = new goalKeeper();

	mAim = new aim();

	mSign = new sign();

	mPlayer = new player();
	mPlayer->mNickName = mProfile->mNickName;
	mPlayer->mShirtNumber = mProfile->mShirtNumber;
	mPlayer->load();

	mPlayerGraphics = new playerGraphics();
	mPlayerGraphics->load();

	mBall->load();

	mTimer = new timer();
	mTimer->mTimeLimit = 20.0f;


	mShotCalculator = new shotCalculator();

	mDefender = new defender();
	mDefender->mNumberOfDefenders = 3;

	mMultiPlayer = new multiPlayer();

	mGameModeManager = new gameModeManager();

	mScoreBoard = new scoreBoard();

	mReplayManager = new replayManager();


	mTargetModel = new targetModel();

	mMatchScreen = new matchScreen;

	mPlaying = false;
	mGameResourcesLoaded = false;
	mShotConfirmed = false;

	mGameMode = NoGameMode;

	int maxdif = mProfile->mUnlockedStageNumber / ((MAX_MAPS * 3) - 2);
	if (maxdif > 2)
		maxdif = 2;
	mGameDifficulty = maxdif;

	mGameDistanceDifficulty = 0;


	mCountry = "ad02";

	mRivalCountry = "ad02";

	mPurchasedStars = 0;

	mProVersion = 0;

	mBackButtonEnable = true;

	mGamePaused = false;


	mShowMatchResult = false;

	enableMenu();  

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void footballCraftApp::showInterstitialAds()
{

	mAdShowCounter ++;
	if (mAdShowCounter % mAdShowFrequency != 0)
		return;

	if (mProfile->mProVersion == 0)
	{

		if (profileRepository::getAdvertisementReady(0) == 1 )
		{
			profileRepository::setAdvertisementReady(0, 0);
			reqInterstitial = 1; // admob goster
#if defined(IS_ANDROID)//pirpir
			engine::getInstance()->pause();
#else
            engine::getInstance()->mSoundManager->pauseSound(13);
#endif

		}
		else if (profileRepository::getAdvertisementReady(1) == 1 )
		{
			profileRepository::setAdvertisementReady(1, 0);
			reqInterstitial = 2; // chartboost goster
#if defined(IS_ANDROID)//pirpir
            engine::getInstance()->pause();
#else
            engine::getInstance()->mSoundManager->pauseSound(13);
#endif

		}
		else
		{
			reqInterstitial = 3; // chartboost ve admob yukle
		}


	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void footballCraftApp::prepareNewOnline()
{
#ifdef IS_IOS
    mAutoMatchTimer = 120.0f;
    disableMenu();
#endif
    
    
    
	mMultiplayerCurrentShotIndex = 0;

	mRivalLeaved = false;

	int powerbonus = 0;
	int swervebonus = 0;
	int pokerfacebonus = 0;

	if (mPlayer->mShoeType == 1 || mPlayer->mShoeType == 3)
		powerbonus = 1;
	if (mPlayer->mShoeType == 4)
		powerbonus = 2;

	if (mPlayer->mShoeType == 2 || mPlayer->mShoeType == 3)
		swervebonus = 1;
	if (mPlayer->mShoeType == 4)
		swervebonus = 2;

	if (mPlayer->mBallType == 1)
		pokerfacebonus = 1;
	if (mPlayer->mBallType == 2)
		pokerfacebonus = 2;

	mUserInitNetworkInfo.mReplayVersion = REPLAY_VERSION;

	mUserInitNetworkInfo.mPlayerNetworkId = mOwnerNetworkId;

	mUserInitNetworkInfo.mTeamName = mProfile->mTeamName;

	mUserInitNetworkInfo.mUserPlayerData.mBallType = mProfile->mBallType;
	mUserInitNetworkInfo.mUserPlayerData.mCountry = mProfile->mCountry;
	mUserInitNetworkInfo.mUserPlayerData.mHairColor1 = mProfile->mHairColor;
	mUserInitNetworkInfo.mUserPlayerData.mHairType = mProfile->mHairType;
	mUserInitNetworkInfo.mUserPlayerData.mPlayerNickName = mProfile->mNickName;
	mUserInitNetworkInfo.mUserPlayerData.mPlayerShirtNumber = mProfile->mShirtNumber;
	mUserInitNetworkInfo.mUserPlayerData.mRivalCountry = mProfile->mCountry;
	mUserInitNetworkInfo.mUserPlayerData.mShirtColor1 = mProfile->mPriShirtColor;
	mUserInitNetworkInfo.mUserPlayerData.mShirtColor2 = mProfile->mSecShirtColor;
	mUserInitNetworkInfo.mUserPlayerData.mShirtColor3 = mProfile->mThiShirtColor;
	mUserInitNetworkInfo.mUserPlayerData.mShirtType = mProfile->mShirtType;
	mUserInitNetworkInfo.mUserPlayerData.mShoeType = mProfile->mShoeType;
	mUserInitNetworkInfo.mUserPlayerData.mShortColor1 = mProfile->mPriShortColor;
	mUserInitNetworkInfo.mUserPlayerData.mShortColor2 = mProfile->mSecShortColor;
	mUserInitNetworkInfo.mUserPlayerData.mShortType = mProfile->mShortType;
	mUserInitNetworkInfo.mUserPlayerData.mSkinType = mProfile->mSkinType;
	mUserInitNetworkInfo.mUserPlayerData.mSockColor1 = mProfile->mPriSockColor;
	mUserInitNetworkInfo.mUserPlayerData.mSockColor2 = mProfile->mSecSockColor;
	mUserInitNetworkInfo.mUserPlayerData.mSockType = mProfile->mSockType;

	mUserInitNetworkInfo.mShotPowerStars = mProfile->mShotPowerStars + powerbonus;
	mUserInitNetworkInfo.mSwerveStars = mProfile->mSwerveStars + swervebonus;
	mUserInitNetworkInfo.mPokerFaceStars = mProfile->mPokerFaceStars + pokerfacebonus;
	mUserInitNetworkInfo.mKeeperSizeStars = mProfile->mKeeperSizeStars;
	mUserInitNetworkInfo.mKeeperSpeedStars = mProfile->mKeeperSpeedStars;
	mUserInitNetworkInfo.mKeeperAnticipitationStars = mProfile->mKeeperAnticipitationStars;
	mUserInitNetworkInfo.mOnlineMedals = mProfile->mOnlineMedals;


	for (int i = 0; i < 5; i++)
	{
		std::vector<vec3> generatedPoses = generateMixedPositions(1);

		mUserInitNetworkInfo.mBallPoses[i] = generatedPoses[0];
		mUserInitNetworkInfo.mKeeperPoses[i] = generatedPoses[1];
		mUserInitNetworkInfo.mDefenderPoses[i] = generatedPoses[2];
	}


	mRivalInitNetworkInfo.mPlayerNetworkId = "null";
	mRivalShotConfirmNetworkInfo.mPlayerNetworkId = "null";
	mIsCpuMultiplayer = false;


	for (int i = 0; i < mProfilePictures.size(); i++)
	{
        if (mProfilePictures[i].mAvatarTexture != NULL)
        {
       		mProfilePictures[i].mAvatarTexture->release();

            delete mProfilePictures[i].mAvatarTexture;
            mProfilePictures[i].mAvatarTexture = NULL;

            delete [] mProfilePictures[i].mTextureBuffer;
            mProfilePictures[i].mTextureBuffer = NULL;
        }
	}

	if (mRivalNickTextureBuffer != NULL)
	{
		delete [] mRivalNickTextureBuffer;
		mRivalNickTextureBuffer = NULL;
		mRivalNickTextureBufferSize = 0;
	}
	mProfilePictures.clear();

	mGameStatus = WaitingNetworkStatus;
	mMatchNetworkDataReady = false;

	mGameMode = OnlineMode;

}

void footballCraftApp::loadSoundResources()
{
	engine::getInstance()->mSoundManager->addSound(0, "assets/sounds/click.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(1, "assets/sounds/error.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(2, "assets/sounds/ball.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(3, "assets/sounds/cross.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(4, "assets/sounds/goal.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(5, "assets/sounds/miss.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(6, "assets/sounds/replay.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(7, "assets/sounds/crowd.wav", 0.2f, true, true);
	engine::getInstance()->mSoundManager->addSound(8, "assets/sounds/goaleffect.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(9, "assets/sounds/goaleffectlow.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(10, "assets/sounds/whistle.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(11, "assets/sounds/matchscreen.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(12, "assets/sounds/strike.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(13, "assets/sounds/menumusic.wav", 0.3f, true, true);
	engine::getInstance()->mSoundManager->addSound(14, "assets/sounds/message.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(15, "assets/sounds/gameend.wav", 1.0f, false, true);

}

void footballCraftApp::prestep()
{

	mGui->update();

	if (mGamePaused)
		return;

	if (mGameStatus == WaitingNetworkStatus)
		return;

	if (mGameStatus == MenuStatus)
	{
		if (mMenuAutoRotateTimer <= 0.0f)
		{
			mMenuYaw += (2.5f * renderer::getInstance()->mDeltaTime);
			if (mMenuYaw > 360)
				mMenuYaw -= 360;

			refreshMenuCamera();
		}
		else
		{
			mMenuAutoRotateTimer -= renderer::getInstance()->mDeltaTime;
		}
	}

	if (mGameMode == OnlineMode && !mUserPlayerTurn && mGameStatus == ShotWatchStatus)
	{
		mShootConnectionWaitTimer -= renderer::getInstance()->mDeltaTime;
		if (mRivalLeaved || mShootConnectionWaitTimer < 0.0f)
		{
			// Connection with other player lost.
			mShotInputs->showLostConnectionScreen();
		}
	}


	if (mGameStatus == LoadingStatus)
	{
		if (engine::getInstance()->renderCountOfInitialImage == 10)
		{
			startLoading();
		}

	}

	mReplayManager->update();


	if (mShotInputs->mLoaded)
	{

		if (mGameStatus == InitStatus || mGameStatus == MenuStatus || mGameStatus == LoadingStatus)
		{
			mShotInputs->buttonPause->mVisible = false;
			mShotInputs->panelTutorialBack->mVisible = false;	
			mShotInputs->labelTutorialInfo->mVisible = false;
			mShotInputs->buttonSkipTutorial->mVisible = false;	
		}
		else
		{
			mShotInputs->buttonPause->mVisible = true;
		}

		if (mGameStatus == ShotDecideStatus)
		{
			if (mGameMode == TutorialMode)
			{
				mShotInputs->buttonSkipTutorial->mVisible = true;	
			}
			else
			{
				mShotInputs->buttonSkipTutorial->mVisible = false;	
			}
			mShotInputs->buttonOk->mVisible = true;


			mShotInputs->imagePowerBack->mVisible = true;
            mShotInputs->imagePowerLines->mVisible = true;
			mShotInputs->imagePowerFront->mVisible = true;

			mSign->mSignImage->mVisible = true;

			mShotInputs->buttonTurnRight->mVisible = true;
			mShotInputs->buttonTurnLeft->mVisible = true;
			mShotInputs->buttonAim->mVisible = true;
			mShotInputs->buttonRightFoot->mVisible = true;
			mShotInputs->buttonLeftFoot->mVisible = true;



			float angle = atan2(mBall->mBallPos.x, (mSoccerField->mSoccerFieldLenght / 2.0f) - mBall->mBallPos.z);


			//camera dir
			vec3 from, to, up;

			from.x =  mBall->mBallPos.x + sin(angle - mathUtil::degreesToRadians(mSign->mSignYawAngle)) * (1.8f + mBall->mDepthOffset);  
			from.y =  0.35f + mBall->mHeightOffset;
			from.z =  mBall->mBallPos.z - cos(angle - mathUtil::degreesToRadians(mSign->mSignYawAngle)) * (1.8f + mBall->mDepthOffset);

			to.x =  mBall->mBallPos.x;  
			to.y =  0.35f + mBall->mHeightOffset;
			to.z =  mBall->mBallPos.z;



			mEngine->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,				
				to.x, to.y, to.z,
				0,1,0);



		}
		else
		{
			mShotInputs->buttonOk->mVisible = false;
			mShotInputs->buttonSkipTutorial->mVisible = false;	

			mShotInputs->imagePowerBack->mVisible = false;
            mShotInputs->imagePowerLines->mVisible = false;
			mShotInputs->imagePowerFront->mVisible = false;
			mShotInputs->buttonAim->mVisible = false;
			mShotInputs->buttonTurnRight->mVisible = false;
			mShotInputs->buttonTurnLeft->mVisible = false;			
			mSign->mSignImage->mVisible = false;
			mShotInputs->buttonRightFoot->mVisible = false;
			mShotInputs->buttonLeftFoot->mVisible = false;

		}


		if ((mGameStatus == ReplayStartedStatus || mGameStatus == ReplayStatus) && !mReplayManager->mReplayLoaded && (mEngine->mRenderer->mTime / 500000) % 2  == 0)
		{
			mShotInputs->replayImage->mVisible = true;
		}
		else
		{
			mShotInputs->replayImage->mVisible = false;
		}

		if (mGameStatus == ReplayStartedStatus || mGameStatus == ReplayStatus)
		{
			mShotInputs->buttonStopReplay->mVisible = true;
		}
		else
		{
			mShotInputs->buttonStopReplay->mVisible = false;
		}

		if (mSnapShotReplay > 0)
		{
			mShotInputs->buttonPause->mVisible = false;
			mShotInputs->buttonStopReplay->mVisible = false;
		}
	}




	if (mShotConfirmed)
	{
		// buraya dikkat kend sutumdan baska bir de multiplayerdan geliyor cunku
		// lokalinden sorumlu olacak yada multiplayer compability eklicen
		if (mGameMode == OnlineMode && !mUserPlayerTurn)
			mShotCalculator->mReplayData->mReplayRawData.mVersion = mRivalInitNetworkInfo.mReplayVersion;
		else
			mShotCalculator->mReplayData->mReplayRawData.mVersion = REPLAY_VERSION; // kendi sutum

		shotOk();
		mShotConfirmed = false;

	}

	if (mStopReplayWanted)
	{
		mPlayer->getPropertiesFromProfile();
		renderer::getInstance()->mSlowMotion = false;
		renderer::getInstance()->mSuperSlowMotion = false;
		mReplayManager->mGoodGoalReplayFinished = true;
		mReplayStoppedByUser = true;
		mStopReplayWanted = false;

		if (mReplayManager->mReplayLoaded)
		{
			mMenuWanted = gui::BestGoalsMenu;
            mShowAds = false;
			exitMatch();
		}
	}


	mPlayer->update();

	mBall->update();

	mShotInputs->update();



	if (mGameStatus != MenuStatus && mGameStatus != InitStatus && mGameStatus != LoadingStatus)
	{
		mTimer->update();
		mSoccerField->update();
		mGoalKeeper->update();


		if (mGameMode == HitTargetsMode)
		{
			mTargetModel->update();
		}
	}

	if (mGameStatus == ShotDecideStatus)
	{
		mAim->update(mSoccerField->mSoccerFieldLenght, mBall->mBallPos);
		mSign->update(mSoccerField->mSoccerFieldLenght, mBall->mBallPos);
	}




	if( mGameStatus != MenuStatus &&
		mGameStatus != InitStatus && mGameStatus != NoStatus && mGameStatus != LoadingStatus)
	{
		mGameModeManager->update();
	}
	else
	{
		shaderDB::setScreenFactor(1.0);
		mGameModeManager->mLightenScreen = false;	
	}

}

int footballCraftApp::getGameStatus()
{
	return (int)mGameStatus;
}

void footballCraftApp::setGameStatus(int status)
{
	if (mGameStatus != MenuStatus && status == MenuStatus)
		enableMenu();
	mGameStatus = status;
}

void footballCraftApp::startLoading()
{

	LOGE("start loading geldim");

	if (mLoadType  == GameLoading)
	{
		int powerbonus = 0;
		int swervebonus = 0;
		int pokerfacebonus = 0;

		if (mPlayer->mShoeType == 1 || mPlayer->mShoeType == 3)
			powerbonus = 1;
		if (mPlayer->mShoeType == 4)
			powerbonus = 2;

		if (mPlayer->mShoeType == 2 || mPlayer->mShoeType == 3)
			swervebonus = 1;
		if (mPlayer->mShoeType == 4)
			swervebonus = 2;

		if (mPlayer->mBallType == 1)
			pokerfacebonus = 1;
		if (mPlayer->mBallType == 2)
			pokerfacebonus = 2;


		mCurrentShotPowerStars = mProfile->mShotPowerStars + powerbonus;
		mCurrentSwerveStars = mProfile->mSwerveStars + swervebonus;
		mCurrentPokerFaceStars = mProfile->mPokerFaceStars + pokerfacebonus;

		mGameModeManager->mGoalCount = 0;
		mGameModeManager->mRivalGoalCount = 0;


		mReplayManager->mReplayLoaded = false;
		mReplayManager->mGoodGoalReplayFinished = true;
		mReplayStoppedByUser = false;
		mColorsChosen = false;
		mSkinColorsChosen = false;

		startPlay();
	}
	else if (mLoadType  == ReplayLoading)
	{


		mGameStatus = ReplayStatus;

		int score = mShotCalculator->mReplayData->mReplayRawData.mScore;

		// replay version zaten replay dosyasindan geliyor

		shotOk();

		mShotCalculator->mReplayData->mReplayRawData.mScore = score;

		mReplayIniting = true;
		startReplay();
		mReplayIniting = false;

		//createColorTextures(false);

		startReplay();

		if (mSnapShotReplay == 1 && mReplayType == PlayerReplay)
		{
			mGameStatus = ReplayStartedStatus;
			mReplayManager->mReplayShowCount = 3;
			mShotLifeTime = (float)mShotCalculator->mReplayData->mTargetIndex / 100.0f;

			mPlayer->mPlayerDone = true;
			mPlayer->mActiveAnimation = PlayerIdle2;
			mPlayer->mAnimationTime = 0.0f;
			mPlayer->mActiveAnimationState = transformable::PLAY;

			float mShotStartAngle = atan2(mBall->mBallPos.x, (mSoccerField->mSoccerFieldLenght / 2.0f) - mBall->mBallPos.z);

			matrix matPlayer;
			float totalAngle = -3.14f + mShotStartAngle - mShotCalculator->mReplayData->mReplayRawData.mSignYawAngle * 0.017;
			matPlayer.rotateY(totalAngle);

			vec3 hitoffset(-0.14f, 0.0f, -2.9f);
			if (mShotCalculator->mReplayData->mReplayRawData.mLeftFoot == 1)
				hitoffset.set(-0.14f, 0.0f, -2.9f);

			hitoffset = mathUtil::transformVec3(hitoffset, matPlayer);

			mPlayer->mCurrentTransform.m[12] += hitoffset.x;	
			mPlayer->mCurrentTransform.m[14] += hitoffset.z;
		}
	}

}
void footballCraftApp::step()
{

	if (mGameStatus == WaitingNetworkStatus)
	{
		renderInitImage(true, 1);
		if (mParticipantMode == ParticipantModeAuto)
		{
			mAutoMatchTimer -= renderer::getInstance()->mDeltaTime;

			if (mAutoMatchTimer < 0.02)
			{
				reqDisconnect = 1;

				enableMenu();
				dynamic_cast<playMenu*>(mGui->getMenu(gui::PlayMenu))->mShowGameError = true;
				mPlayer->getPropertiesFromProfile();
				mGui->setMenu(gui::PlayMenu);
				labelAutoMatchTimer->mVisible = false;
				return;
			}

			labelAutoMatchTimer->mVisible = true;
		
			int it = mAutoMatchTimer;
			std::stringstream ss;
			ss << L(STR_SEARCH_TIME_PREFIX);
			ss << it;
			labelAutoMatchTimer->mText = ss.str();


		}
		return;
	}

	if (mGameStatus == LoadingStatus)
	{
		if (engine::getInstance()->renderCountOfInitialImage < 10)
		{
			if (engine::getInstance()->renderCountOfInitialImage == 1)
			{
				if (mLoadType  == ReplayLoading)
				{
					std::stringstream ss;
					ss << mSavePath;

					if (mReplayType == PlayerReplay)
						ss << "/playerbestgoal";
					else if (mReplayType == WorldReplay)
						ss << "/worldbestgoal";
					else if (mReplayType == TodaysReplay)
						ss << "/worldtodaysbestgoal";

					ss << mReplayIndex;
					ss << ".rep";
					loadReplay(ss.str().c_str());

					prepareReplay();

				}
				else if (mGameMode == TournamentMode)
				{		
					mMatchScreen->update();
					if (!mPlayedLastLevel || mCurrentStage.mCountry.compare("DD"))
						engine::getInstance()->mSoundManager->playSound(11);
				}
				else if (mGameMode == OnlineMode)
				{
					mMatchScreen->updateOnline();
					engine::getInstance()->mSoundManager->playSound(11);
				}

			}

			engine::getInstance()->renderCountOfInitialImage ++;

			if (mLoadType  == GameLoading && (mGameMode == TournamentMode || mGameMode == OnlineMode))
				mMatchScreen->render();
			else
				renderInitImage();

			return;
		}
	}


	if (mShowMatchResult)
	{
		mMatchScreen->renderPostGame();		
	}

	if (mGameStatus == MenuStatus)
	{
		mGui->render();
	}



	if(mGameStatus != InitStatus && mGameStatus != LoadingStatus)
	{
		mBall->render();
	}

	if ( mGameStatus != MenuStatus && mGameStatus != InitStatus && mGameStatus != LoadingStatus)
	{
		mSoccerField->render();

		if (mReplayManager->mReplayShowCount != 2 || (mGameStatus != ReplayStatus &&  mGameStatus != ReplayStartedStatus))
			mSoccerField->postRender();

		if (mGameMode == HitTargetsMode)
		{
			mTargetModel->render();
		}


		if (mGameMode != HitTargetsMode)
		{
			mGoalKeeper->render();

			for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
			{
				mDefender->update(i);

				mDefender->render(i);
			}			

		}



		mBall->renderShadow();

		if (mGameMode != HitTargetsMode)
		{
			for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
			{				
				mDefender->renderShadow(i);
			}
			mGoalKeeper->renderShadow();
		}

		mPlayer->renderShadow();

		if (mReplayManager->mReplayShowCount != 2 || (mGameStatus != ReplayStatus &&  mGameStatus != ReplayStartedStatus))
			mBall->renderBallWay();
	}

	if(mGameStatus != InitStatus && mGameStatus != LoadingStatus)
	{
		mPlayer->render();
	}

	if (mReplayManager->mReplayShowCount == 2 && (mGameStatus != ReplayStatus || mGameStatus != ReplayStartedStatus))
		if ( mGameStatus != MenuStatus && mGameStatus != InitStatus && mGameStatus != LoadingStatus)
		{
			mBall->renderBallWay();
		}

		if (mReplayManager->mReplayShowCount == 2 && (mGameStatus != ReplayStatus || mGameStatus != ReplayStartedStatus))
			mSoccerField->postRender();

		if (mGameStatus == ShotDecideStatus)
		{
			mAim->render();

			//mTimer->render();
		}

		mScoreBoard->render();

		mShotInputs->render();


}

void footballCraftApp::poststep()
{

	if (mGameStatus == ShotDecideStatus)
	{
		mTimer->render();
	}
}


void footballCraftApp::restoreGPUdatas()
{

}


void footballCraftApp::initGPU()
{
	mGui->onSurfaceCreated();
}

void footballCraftApp::init(int w, int h)
{
	mGui->createGui(w, h);

	mGui->setMenu(gui::MainMenu);

	mMatchScreen->load();



	labelAutoMatchTimer = new label(0.1, 0.1, "Search Time : 60");


	labelAutoMatchTimer->setTextColor(1.0, 1.0, 1.0, 1.0);
	labelAutoMatchTimer->setDownTextColor(1.0, 1.0, 1.0, 1.0);
	labelAutoMatchTimer->mFont = mGui->mBiggerFont;
	engine::getInstance()->mGuiManager->addComponent(labelAutoMatchTimer);

	labelAutoMatchTimer->mVisible = false;

	float wt,ht;
	mGui->mBiggerFont->getTextSize(labelAutoMatchTimer->mText, &wt, &ht);

	float width = wt / (float)renderer::getInstance()->mWidth;
	float height = ht / (float)renderer::getInstance()->mHeight;

	float x = 0.5 - width * 0.5;
	float y = 0.81 - height * 0.5;

	labelAutoMatchTimer->mLeft = x;
	labelAutoMatchTimer->mTop = y;

}

void footballCraftApp::playInitSound()
{
	if (!mShowMatchResult && !engine::getInstance()->mSoundManager->isSoundPlaying(13) && mGameStatus == MenuStatus)
		engine::getInstance()->mSoundManager->playSound(13);

}

void footballCraftApp::exitMatch()
{
	mPlayer->getPropertiesFromProfile();
	mReplayManager->mReplayLoaded = false;
	enableMenu();
	mGameStatus = MenuStatus;
	mExitMatchWanted = 1;

	mReplayManager->mGoodGoalReplayFinished = true;
	mReplayStoppedByUser = false;
	mColorsChosen = false;
	mSkinColorsChosen = false;

	for (int i = 4; i < 10; i++)
	{
		//if (engine::getInstance()->mSoundManager->isSoundPlaying(i))
		{	
			engine::getInstance()->mSoundManager->stopSound(i);
		}

	}

	mShotInputs->buttonPause->mVisible = false;
	mShotInputs->panelTutorialBack->mVisible = false;	
	mShotInputs->labelTutorialInfo->mVisible = false;
	mShotInputs->buttonOk->mVisible = false;
	mShotInputs->buttonSkipTutorial->mVisible = false;	

	mShotInputs->imagePowerBack->mVisible = false;
    mShotInputs->imagePowerLines->mVisible = false;
	mShotInputs->imagePowerFront->mVisible = false;
	mShotInputs->buttonAim->mVisible = false;
	mShotInputs->buttonTurnRight->mVisible = false;
	mShotInputs->buttonTurnLeft->mVisible = false;			
	mSign->mSignImage->mVisible = false;
	mShotInputs->buttonRightFoot->mVisible = false;
	mShotInputs->buttonLeftFoot->mVisible = false;

	if (!mShowMatchResult)
	{

		if (mMenuWanted >= 0)
		{
			mGui->setMenu((gui::MenuEnum)mMenuWanted);
		}
		else
		{
			mGui->setMenu(gui::PlayMenu);
		}

		mMenuWanted = -1;

		if (mShowAds == true) 
		showInterstitialAds();

		mShowAds = true;
	}
}

void footballCraftApp::exitApp()
{
	delete (mGui);
	mGui = NULL;

	delete (mSoccerField);
	mSoccerField = NULL;

	delete (mBall);
	mBall = NULL;

	delete (mAim);
	mAim = NULL;

	delete (mSign);
	mSign = NULL;

	delete (mShotInputs);
	mShotInputs = NULL;

	delete (mGoalKeeper);
	mGoalKeeper = NULL;

	delete (mPlayer);
	mPlayer = NULL;

	delete (mShotCalculator);
	mShotCalculator = NULL;

	delete (mTimer);
	mTimer = NULL;

	delete (mShotCalculator);
	mShotCalculator = NULL;

	delete (mDefender);
	mDefender = NULL;


}


void footballCraftApp::backPressed()
{
	if(!mBackButtonEnable || mGamePaused)
	{
		if(mGameStatus == MenuStatus && dynamic_cast<mainMenu*>(mGui->getMenu(gui::MainMenu))->buttonDailyBonusClose != NULL )
			if (dynamic_cast<mainMenu*>(mGui->getMenu(gui::MainMenu))->buttonDailyBonusClose->mVisible == true)
			{
				dailybonusclose_click(0,0,0,0);
			}

		if(mGameStatus == MenuStatus && dynamic_cast<mainMenu*>(mGui->getMenu(gui::MainMenu))->buttonGiftClose != NULL )
			if (dynamic_cast<mainMenu*>(mGui->getMenu(gui::MainMenu))->buttonGiftClose->mVisible == true)
			{
				giftclose_click(0,0,0,0, true);
			}
		if(mGameStatus == MenuStatus && dynamic_cast<mainMenu*>(mGui->getMenu(gui::MainMenu))->buttonCloseGameService != NULL )
			if (dynamic_cast<mainMenu*>(mGui->getMenu(gui::MainMenu))->buttonCloseGameService->mVisible == true)
			{
				gameserviceesclose_click(0,0,0,0);
			}

				return;
	}

	if (mGameStatus == WaitingNetworkStatus && mParticipantMode == ParticipantModeAuto)
	{
		reqDisconnect = 1;

		enableMenu();
		dynamic_cast<playMenu*>(mGui->getMenu(gui::PlayMenu))->mShowGameError = true;
		mPlayer->getPropertiesFromProfile();
		mGui->setMenu(gui::PlayMenu);
		labelAutoMatchTimer->mVisible = false;
	}
	else
	{
		if(mGameStatus != MenuStatus && 
			mGameStatus != InitStatus && mGameStatus != NoStatus && mGameStatus != LoadingStatus)
		{
			pauseGame_click(0,0,0,0);
		}
		else
		{
			mGui->backPressed();
		}
	}
}

void footballCraftApp::shotOk()
{

	if (mGameMode == OnlineMode && mGameStatus != ReplayStatus)
	{
		if (mUserPlayerTurn)
		{
			mUserShotConfirmNetworkInfo.mShootIndex = mMultiplayerCurrentShotIndex;
			mUserShotConfirmNetworkInfo.mLeftFoot = mCurrentLeftFoot;

			mUserShotConfirmNetworkInfo.mSignYawAngle = mSign->mSignYawAngle;
			mUserShotConfirmNetworkInfo.mAimOffsetX = mAim->mAimOffsetX;
			mUserShotConfirmNetworkInfo.mAimOffsetY = mAim->mAimOffsetY;
			mUserShotConfirmNetworkInfo.mShotPowerPercent = mShotInputs->mShotPowerPercent;

		}
		else
		{
			if (mRivalShotConfirmNetworkInfo.mPlayerNetworkId.compare("null") != 0 &&
				mRivalShotConfirmNetworkInfo.mShootIndex == mMultiplayerCurrentShotIndex)
			{
				mCurrentLeftFoot = mRivalShotConfirmNetworkInfo.mLeftFoot;

				mSign->mSignYawAngle = mRivalShotConfirmNetworkInfo.mSignYawAngle ;
				mAim->mAimOffsetX = mRivalShotConfirmNetworkInfo.mAimOffsetX;
				mAim->mAimOffsetY = mRivalShotConfirmNetworkInfo.mAimOffsetY;
				mShotInputs->mShotPowerPercent = mRivalShotConfirmNetworkInfo.mShotPowerPercent;

			}

		}

	}

	if (mShotInputs->mLoaded)
		mShotInputs->buttonOk->mVisible = false;

	mTimer->mEnabled = false;


	float angle = atan2(mBall->mBallPos.x, (mSoccerField->mSoccerFieldLenght / 2.0f) - mBall->mBallPos.z);


	//fov 14.0
	mEngine->mRenderer->mScene->getCamera()->changeProjectionMatrix(30.0f, mEngine->mRenderer->mRatio, 1.0f, 250.0f);

	vec3 from, to, up;
	from.x =  mBall->mBallPos.x + sin(angle) * 8.0f;  
	from.y =  2.1f;
	from.z =  mBall->mBallPos.z - cos(angle) * 8.0f;

	to.x =  mBall->mBallPos.x;  
	to.y =  1.4f;
	to.z =  mBall->mBallPos.z;

	mEngine->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,
		to.x, to.y, to.z,
		0,1,0);

	mBall->mPreviousDifLen = 0.0f;


	mPlayer->mActiveAnimation = PlayerMoveBack;
	mPlayer->mAnimationTime = mPlayer->mPreAnimationStartOffset;
	mPlayer->mActiveAnimationState = transformable::PLAY;

	mPlayer->mCurrentTransform = calculatePlayerShootOffsetTransform();

	if (mShotCalculator->mReplayData->mReplayRawData.mVersion == 1) //2 , 3 vs shot okdan once ne gerekirse
	{
		// burada hersey version 1 icin gecerli diger version icin yamalar buraya mesala 
		
		//mMaxShotPower = 30.0f + mCurrentShotPowerStars * 1.25f; // max 30 - 42.5 pure, 30 - 45 with bonus
		//mMaxShotSwerve = 24.0f - mCurrentSwerveStars * 1.2f; // max 24 - 12 pure, 24 - 9.6 with bous
		//mMaxDecisionWaitTime = 1.0f + (float)(mCurrentPokerFaceStars) * 0.075f - (float)(mCurrentKeeperAnticipitationStars) * 0.075f;

		// tabi bu yamalar teste tabi olacak

	}

	mShotVelocity = mMaxShotPower * (mShotInputs->mShotPowerPercent / 100.0f) * 0.8f + mMaxShotPower * 0.2f ;


	mShotLifeTime = 0.0f;

	float sinAim = (-mAim->mAimOffsetY / 180.0f) * 0.9 + 0.05f;
	float cosAim = sqrt(1.0 - sinAim * sinAim);
	float vertical = sinAim * mShotVelocity;
	float horizontal = cosAim * mShotVelocity;

	float vectorAngle = mathUtil::degreesToRadians(mSign->mSignYawAngle) - angle;

	mBall->mBallVector.x = horizontal * sin(vectorAngle);
	mBall->mBallVector.y = vertical;
	mBall->mBallVector.z = horizontal * cos(vectorAngle);

	mBall->mBallPreviousVector = mBall->mBallVector;

	if(mGameStatus != ReplayStatus)
		mGameStatus = ShotConfirmedStatus;

	mEngine->mRenderer->resetTiming();


	mBackButtonEnable = false;

	mShotCalculator->calculateBallWay();

	mBackButtonEnable = true;

	if (mGameMode == OnlineMode && mGameStatus != ReplayStatus)
	{
		if (mUserPlayerTurn)
		{
			mUserShotConfirmNetworkInfo.mScore = mShotCalculator->mReplayData->mReplayRawData.mScore;			
			statusDataReady = 1;
		}
		else
		{
			if (mRivalShotConfirmNetworkInfo.mPlayerNetworkId.compare("null") != 0 &&
				mRivalShotConfirmNetworkInfo.mShootIndex == mMultiplayerCurrentShotIndex)
			{
				// A CPU opponent has no independent device computing its own authoritative
				// score - our own calculateBallWay() above (run with the CPU's injected shot
				// params) is the only score that exists, so it must not be overwritten.
				if (!mIsCpuMultiplayer)
					mShotCalculator->mReplayData->mReplayRawData.mScore = mRivalShotConfirmNetworkInfo.mScore;
				mRivalShotConfirmNetworkInfo.mShootIndex = -1;
			}
		}
	}

	// bug unknown
	if (mShotCalculator->mReplayData->mReplayRawData.mScore > 5000)
	{
		mShotCalculator->mReplayData->mReplayRawData.mScore = 0;
		mShotCalculator->mReplayData->mShotEndRegion = SoccerFieldOutRegion;

	}
	if (mShotCalculator->mReplayData->mShotEndRegion == SoccerGoalRegion)
	{
		if (mGameMode == OnlineMode)
		{
			if (mUserPlayerTurn)
			{
				mGameModeManager->mGoalCount ++;
			}
			else
			{
				mGameModeManager->mRivalGoalCount ++;
			}
		}
		else
			mGameModeManager->mGoalCount ++;
	}


	if (mShotCalculator->mReplayData->mReplayRawData.mScore >= 1250 && mGameStatus != ReplayStatus && mGameStatus != ReplayLoading)
		engine::getInstance()->mSoundManager->playSound(12);

	mEngine->mRenderer->resetTiming();


	if (mGameMode != HitTargetsMode && mGameMode != TutorialMode )
	{
		int y,m,d;
		profileRepository::getDate(&y, &m, &d);

		if (mGameStatus != ReplayStatus && (mGameMode != OnlineMode || mUserPlayerTurn))
		{
			std::stringstream sstodays;
			sstodays << mSavePath;
			sstodays << "/playertodaysbestgoal.rep";
			if (mProfile->mPlayerTodaysBestGoal.mScore > 0)
			{
				if(mProfile->mPlayerTodaysBestGoal.mYear != y ||
					mProfile->mPlayerTodaysBestGoal.mMonth != m ||
					mProfile->mPlayerTodaysBestGoal.mDay != d)
				{
					mProfile->mPlayerTodaysBestGoal.mScore = 0;
					remove(sstodays.str().c_str());
				}
			}



			if (mShotCalculator->mReplayData->mReplayRawData.mScore > mProfile->mPlayerTodaysBestGoal.mScore)
			{

				if (mProfile->mPlayerTodaysBestGoal.mScore > 0)
				{
					mProfile->mPlayerTodaysBestGoal.mScore = 0;
					remove(sstodays.str().c_str());
				}

				if (saveReplay(sstodays.str().c_str()) == true)
				{
					mProfile->mPlayerTodaysBestGoal.mScore = mShotCalculator->mReplayData->mReplayRawData.mScore;
					mProfile->mPlayerTodaysBestGoal.mNickName = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mPlayerNickName;
					mProfile->mPlayerTodaysBestGoal.mCountry = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mCountry;
					mProfile->mPlayerTodaysBestGoal.mYear = y;
					mProfile->mPlayerTodaysBestGoal.mMonth = m;
					mProfile->mPlayerTodaysBestGoal.mDay = d;
					mProfile->mPlayerTodaysBestGoal.mDeviceId = profileRepository::getMobileId();

					size_t replaysize = mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();
					int size = replaysize;
					unsigned char* data = new unsigned char[replaysize];
					size_t cursor = 0;
					mShotCalculator->mReplayData->mReplayRawData.serialize(data, &cursor);

					mProfile->mPlayerTodaysBestGoal.mReplaySize = size;
					mProfile->mPlayerTodaysBestGoal.mReplayData = data;
				}
			}

			mProfile->saveHighScores();
		}

		if (mGameStatus != ReplayStatus && (mGameMode != OnlineMode || mUserPlayerTurn))
		{
			for (int i = 0; i < 10; i++)
			{
				if(mShotCalculator->mReplayData->mReplayRawData.mScore > mProfile->mBestGoals[i].mScore)
				{
					

					if (mProfile->mBestGoals[9].mScore > 0)
					{
						std::stringstream ssremove; 
						ssremove << mSavePath;   		
						ssremove << "/playerbestgoal9.rep";	    				
						remove(ssremove.str().c_str());
					}

					for (int j = 9; j > i; j--)
					{
						if(mProfile->mBestGoals[j - 1].mScore > 0)
						{
							mProfile->mBestGoals[j] = mProfile->mBestGoals[j - 1];

							std::stringstream ssold; 
							ssold << mSavePath;   		
							ssold << "/playerbestgoal";
							ssold << (j - 1);
							ssold << ".rep";

							std::stringstream ssnew; 
							ssnew << mSavePath;   		
							ssnew << "/playerbestgoal";
							ssnew << (j);
							ssnew << ".rep";

							rename(ssold.str().c_str(), ssnew.str().c_str());

						}
					}

					mProfile->mBestGoals[i].mScore = mShotCalculator->mReplayData->mReplayRawData.mScore;
					mProfile->mBestGoals[i].mNickName = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mPlayerNickName;
					mProfile->mBestGoals[i].mCountry = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mCountry;
					mProfile->mBestGoals[i].mYear = y;
					mProfile->mBestGoals[i].mMonth = m;
					mProfile->mBestGoals[i].mDay = d;
					mProfile->mBestGoals[i].mDeviceId = profileRepository::getMobileId();

					size_t replaysize = mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();
					int size = replaysize;
					unsigned char* data = new unsigned char[replaysize];
					size_t cursor = 0;
					mShotCalculator->mReplayData->mReplayRawData.serialize(data, &cursor);

					mProfile->mBestGoals[i].mReplaySize = size;
					mProfile->mBestGoals[i].mReplayData = data;

					std::stringstream ss;    
					ss << mSavePath;   		
					ss << "/playerbestgoal";
					ss << i;
					ss << ".rep";

					saveReplay(ss.str().c_str());

					mProfile->saveHighScores();

					break;				

				}
			}

			mProfile->mTotalShots ++;
			mProfile->mTotalScore += mShotCalculator->mReplayData->mReplayRawData.mScore;
			mProfile->mGold += mShotCalculator->mReplayData->mReplayRawData.mScore / 2;

			if (mShotCalculator->mReplayData->mReplayRawData.mScore <= 0)
			{
				mStrikesInARow = 0;
				mGoalsInARow = 0;
			}
			else if (mShotCalculator->mReplayData->mReplayRawData.mScore < 1250)
			{
				mStrikesInARow = 0;
				mGoalsInARow ++;
			}
			else if (mShotCalculator->mReplayData->mReplayRawData.mScore >= 1250)
			{
				mStrikesInARow ++;
				mGoalsInARow ++;
			}

			if (mStrikesInARow > mProfile->mBestStrikesInARow)
			{
				mProfile->mBestStrikesInARow = mStrikesInARow;
			}
			if (mGoalsInARow > mProfile->mBestGoalsInARow)
			{
				mProfile->mBestGoalsInARow = mGoalsInARow;
			}

			updateAchivementStatus();

			mProfile->saveProfile();		
			mainMenu* men = dynamic_cast<mainMenu*>(mGui->getMenu(gui::MainMenu));
			men->updateGoldLabel();
		}

	}
	else
	{
		// hittargts mode only add stats
		if (mGameMode != TutorialMode)
		{
			mProfile->mTotalShots ++;
			mProfile->mTotalScore += mShotCalculator->mReplayData->mReplayRawData.mScore;
			mProfile->mGold += mShotCalculator->mReplayData->mReplayRawData.mScore / 2;
			mProfile->saveProfile();
			mainMenu* men = dynamic_cast<mainMenu*>(mGui->getMenu(gui::MainMenu));
			men->updateGoldLabel();
		}
	}

	if(mGameStatus == ReplayStatus)
		mGameStatus = ShotConfirmedStatus;






	mGoalKeeper->mActiveAnimation = GoalKeeperIdle1;
	mGoalKeeper->mAnimationTime = 0.0f;
	mGoalKeeper->mActiveAnimationState = transformable::PLAY;


	if (mDefender->mNumberOfDefenders > 0)
	{
		for (int i = 0; i < MAXDEFENDERS; i++)
		{
			int rtime = rand() % 100;
			mDefender->mActiveAnimations[i] = PlayerIdle3;
			mDefender->mAnimationTimes[i] = rtime;
			mDefender->mActiveAnimationStates[i] = transformable::PLAY;
		}
	}


	if(mShotInputs->mLoaded)
	{
		mShotInputs->buttonTurnLeft->mVisible = false;		
		mShotInputs->buttonTurnRight->mVisible = false;
		mSign->mSignImage->mVisible = false;	
		mShotInputs->buttonRightFoot->mVisible = false;
		mShotInputs->buttonLeftFoot->mVisible = false;
	}

	if (mUsePhoto)
	{
		mSoccerField->mIntensityTimer = 0.0f;
	}
}

void footballCraftApp::updateAchivementStatus()
{

	// first goal
	if (mProfile->mBestGoalsInARow > 0 && mProfile->mAchivementStatus[0] == 0)
	{
		mProfile->mAchivementStatus[0] = 1;
	}

	// first strike
	if (mProfile->mBestStrikesInARow > 0 && mProfile->mAchivementStatus[1] == 0)
	{
		mProfile->mAchivementStatus[1] = 1;
	}
        
	// first multiplayer win
	if (mProfile->mOnlineWins > 0 && mProfile->mAchivementStatus[2] == 0)
	{
		mProfile->mAchivementStatus[2] = 1;
	}

	//Reach 10 At Survival Mode
	if (mProfile->mBestSurvivalScore >= 10 && mProfile->mAchivementStatus[3] == 0)
	{
		mProfile->mAchivementStatus[3] = 1;
	}

	// 5 goals in a row
	if (mProfile->mBestGoalsInARow >= 5 && mProfile->mAchivementStatus[4] == 0)
	{
		mProfile->mAchivementStatus[4] = 1;
	}

	// Complete Easy Tournament
	if (mProfile->mUnlockedStageNumber >= 61 && mProfile->mAchivementStatus[5] == 0)
	{
		mProfile->mAchivementStatus[5] = 1;
	}

	// Score Goal Over 1500 Points
	if (mProfile->mBestGoals[0].mScore >= 1500 && mProfile->mAchivementStatus[6] == 0)
	{
		mProfile->mAchivementStatus[6] = 1;
	}

	// 10 Multiplayer Wins
	if (mProfile->mOnlineWins >= 10 && mProfile->mAchivementStatus[7] == 0)
	{
		mProfile->mAchivementStatus[7] = 1;
	}

	float a = mSoccerField->mSoccerFieldLenght / 2.0f - mShotCalculator->mReplayData->mReplayRawData.mBallPos.z;
	float b = mShotCalculator->mReplayData->mReplayRawData.mBallPos.x;
	float distance = sqrt(a * a + b * b);
	// Score Goal Over Distance 30m
	if (distance >= 30.0f && mShotCalculator->mReplayData->mReplayRawData.mScore > 0 && mProfile->mAchivementStatus[8] == 0)
	{
		mProfile->mAchivementStatus[8] = 1;
	}

	// Reach 20 At Survival Mode
	if (mProfile->mBestSurvivalScore >= 20 && mProfile->mAchivementStatus[9] == 0)
	{
		mProfile->mAchivementStatus[9] = 1;
	}


	// 4 Strikes In A Row
	if (mProfile->mBestStrikesInARow >= 4 && mProfile->mAchivementStatus[10] == 0)
	{
		mProfile->mAchivementStatus[10] = 1;
	}
	

	// 10 Goals In A Row
	if (mProfile->mBestGoalsInARow >= 10 && mProfile->mAchivementStatus[11] == 0)
	{
		mProfile->mAchivementStatus[11] = 1;
	}

	// Complete Medium Tournament
	if (mProfile->mUnlockedStageNumber >= 122 && mProfile->mAchivementStatus[12] == 0)
	{
		mProfile->mAchivementStatus[12] = 1;
	}

	// Reach 30 At Survival Mode
	if (mProfile->mBestSurvivalScore >= 30 && mProfile->mAchivementStatus[13] == 0)
	{
		mProfile->mAchivementStatus[13] = 1;
	}

	// Score Goal Over Distance 40m
	if (distance >= 40.0f && mShotCalculator->mReplayData->mReplayRawData.mScore > 0 && mProfile->mAchivementStatus[14] == 0)
	{
		mProfile->mAchivementStatus[14] = 1;
	}

	// 25 Multiplayer Wins
	if (mProfile->mOnlineWins >= 25 && mProfile->mAchivementStatus[15] == 0)
	{
		mProfile->mAchivementStatus[15] = 1;
	}

	// 20 Goals In A Row
	if (mProfile->mBestGoalsInARow >= 20 && mProfile->mAchivementStatus[16] == 0)
	{
		mProfile->mAchivementStatus[16] = 1;
	}

	// Score Goal Over 1700 Points
	if (mProfile->mBestGoals[0].mScore >= 1700 && mProfile->mAchivementStatus[17] == 0)
	{
		mProfile->mAchivementStatus[17] = 1;
	}

	// 8 Strikes In A Row
	if (mProfile->mBestStrikesInARow >= 8 && mProfile->mAchivementStatus[18] == 0)
	{
		mProfile->mAchivementStatus[18] = 1;
	}

	// Complete Hard Tournament
	if (mProfile->mUnlockedStageNumber >= 183 && mProfile->mAchivementStatus[19] == 0)
	{
		mProfile->mAchivementStatus[19] = 1;
	}


	

	// check if any of achivements needs to published
    for (int i = 0; i < 20; i++)
	{
		if (mProfile->mAchivementStatus[i] == 1)
		{
			reqCheckAchivements = 1;
		}			
	}
}

void footballCraftApp::load()
{
	mLoadingPercent = 0;
	mGameStatus = InitStatus;
	if (!mGameResourcesLoaded)
	{
		loadGameResources();
	}
}

void footballCraftApp::saveReplaysFromProfile()
{
	if (mProfile->mPlayerTodaysBestGoal.mScore > 0 && mProfile->mPlayerTodaysBestGoal.mReplaySize > 0)
	{
		std::stringstream sstodays;
		sstodays << mSavePath;
		sstodays << "/playertodaysbestgoal.rep";

		saveReplay(sstodays.str().c_str(), mProfile->mPlayerTodaysBestGoal.mReplaySize, mProfile->mPlayerTodaysBestGoal.mReplayData);
	}

	for (int i = 0; i < 10; i++)
	{
		if (mProfile->mBestGoals[i].mScore > 0 && mProfile->mBestGoals[i].mReplaySize > 0)
		{
			std::stringstream ssnew; 
			ssnew << mSavePath;   		
			ssnew << "/playerbestgoal";
			ssnew << (i);
			ssnew << ".rep";

			saveReplay(ssnew.str().c_str(), mProfile->mBestGoals[i].mReplaySize, mProfile->mBestGoals[i].mReplayData);
		}

	
	}
}

bool footballCraftApp::saveReplay(const char* fileName, int repsize, unsigned char* repdata)
{
	FILE* file = fopen(fileName,"wb");

	if (file != NULL)
	{
		int chunk = 818;


		fwrite(&chunk, sizeof(int), 1, file);

		
		fwrite(&repsize, sizeof(int), 1, file);
	
		fwrite(repdata, sizeof(unsigned char), repsize, file);

		fflush(file);
		fclose(file);

	}

	return true;
}

bool footballCraftApp::saveReplay(const char* fileName)
{
	FILE* file = fopen(fileName,"wb");

	if (file != NULL)
	{
		int chunk = 818;


		fwrite(&chunk, sizeof(int), 1, file);

		size_t replaysize = mShotCalculator->mReplayData->mReplayRawData.getSerializedSize();
		int size = replaysize;
		unsigned char* data = new unsigned char[replaysize];
		size_t cursor = 0;

		fwrite(&size, sizeof(int), 1, file);

		mShotCalculator->mReplayData->mReplayRawData.serialize(data, &cursor);

		fwrite(data, sizeof(unsigned char), replaysize, file);

		fflush(file);
		fclose(file);

		delete [] data;
	}

	return true;
}

replayRawData footballCraftApp::getReplayInfo(const char* fileName)
{
	replayRawData rawData;
	rawData.mScore = 0;

	FILE* file = fopen(fileName,"rb");

	if (file != NULL)
	{
		int chunk;
		int size;


		fread(&chunk, sizeof(int), 1, file);
		if (chunk != 818)
		{
			//LOGE("corrupted replay file chunk %i", chunk);

			fclose(file);
			return rawData;
		}

		fread(&size, sizeof(int), 1, file);

		unsigned char* data = new unsigned char[size];
		fread(data, sizeof(unsigned char), size, file);
		size_t cursor = 0;
		rawData.deserialize(data, &cursor);

		fclose(file);

		delete [] data;
	}

	return rawData;
}


bool footballCraftApp::loadReplay(const char* fileName)
{

	FILE* file = fopen(fileName,"rb");

	if (file != NULL)
	{
		int chunk;
		int size;


		fread(&chunk, sizeof(int), 1, file);
		if (chunk != 818)
		{
			//LOGE("corrupted replay file chunk %i", chunk);

			fclose(file);
			return false;
		}

		fread(&size, sizeof(int), 1, file);

		unsigned char* data = new unsigned char[size];
		fread(data, sizeof(unsigned char), size, file);
		size_t cursor = 0;
		mShotCalculator->mReplayData->mReplayRawData.deserialize(data, &cursor);

		fclose(file);

		delete [] data;
	}
	else
	{
		//LOGE("no replay file");
	}


	return true;

}



void footballCraftApp::startReplay()
{
	mActionSoundPlayed = false;
	mActionSoundPlayed2 = false;
	mGameModeManager->mWaitTimer = 0.0f;

	mSoccerField->mNetAnimationTime = 0.0f;
	mBall->mFirstTouchSoccerGoalIndex = -1;

	if (!mGameResourcesLoaded)
	{
		loadGameResources();
	}

	mShotLifeTime = 0.0f;



	mBall->mCurrentBallPos.x = mBall->mBallPos.x = mBall->mBallPreviousPos.x = mShotCalculator->mReplayData->mBallWayList[0].m[12];
	mBall->mCurrentBallPos.y = mBall->mBallPos.y = mBall->mBallPreviousPos.y = mShotCalculator->mReplayData->mBallWayList[0].m[13];
	mBall->mCurrentBallPos.z = mBall->mBallPos.z = mBall->mBallPreviousPos.z = mShotCalculator->mReplayData->mBallWayList[0].m[14];

	mBall-> mPreviousDifLen = 0.0f;

	mDefender->calculateAngles(mBall->mBallPos);

	float angle = atan2(mBall->mBallPos.x, (mSoccerField->mSoccerFieldLenght / 2.0f) - mBall->mBallPos.z);


	//fov 14.0
	mEngine->mRenderer->mScene->getCamera()->changeProjectionMatrix(30.0f, mEngine->mRenderer->mRatio, 1.0f, 250.0f);

	vec3 from, to, up;
	from.x =  mBall->mBallPos.x + sin(angle) * 8.0f;  
	from.y =  2.1f;
	from.z =  mBall->mBallPos.z - cos(angle) * 8.0f;

	to.x =  mBall->mBallPos.x;  
	to.y =  1.4f;
	to.z =  mBall->mBallPos.z;

	mEngine->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,		
		to.x, to.y, to.z,
		0,1,0);





	mGoalKeeper->mInterpolateCount = 0;
	mGoalKeeper->mInterpolateIndexId = -1;
	mGoalKeeper->mFid = 0;

	mEngine->mRenderer->resetTiming();

	if (!mReplayIniting)
		disableMenu();

	mPlayer->mActiveAnimation = PlayerMoveBack;
	mPlayer->mAnimationTime = mPlayer->mPreAnimationStartOffset;
	mPlayer->mActiveAnimationState = transformable::PLAY;

	mActionAnimStarted = false;
	mActionStartOffset = 0.0f;

	mGoalKeeper->mActiveAnimation = GoalKeeperIdle1;
	mGoalKeeper->mAnimationTime = 0.0f;
	mGoalKeeper->mActiveAnimationState = transformable::PLAY;

	mGoalKeeper->mPos = mShotCalculator->mReplayData->mGoalKeeperPosList[0];

	mGameStatus = ReplayStatus;

	//mEngine->mRenderer->mSlowMotion = true;

	if (mReplayManager->mReplayShowCount == 0 && mReplayManager->mGoodGoalReplayFinished) {
		if (!mReplayIniting)
		createColorTextures(false);
	}

	if(!mReplayIniting)
	{
		mReplayManager->mReplayShowCount ++;
		shaderDB::setScreenFactor(1.0f);
	}

	mPlayer->mCurrentTransform  = calculatePlayerShootOffsetTransform(true); // bu uc

	renderer::getInstance()->mClearColor[0] = 8.0f / 255.0f;
	renderer::getInstance()->mClearColor[1] = 13.0f / 255.0f;
	renderer::getInstance()->mClearColor[2] =  21.0f / 255.0f;

	if (!engine::getInstance()->mSoundManager->isSoundPlaying(7) && !mReplayIniting)
		engine::getInstance()->mSoundManager->playSound(7);

	mBall->mGoalEffectTimer = -1.0f;

}

void footballCraftApp::reloadRivalNickNameTexture()
{
	mPlayerGraphics->mReadyForRender = false; 
	if (mRivalNickTextureBuffer != NULL)
	{

		texture* dyntexture = new texture();
		dyntexture->setTextureID(fileManager::loadJPGTextureFromBuffer(mRivalNickTextureBuffer, mRivalNickTextureBufferSize));
		mPlayerGraphics->mDynamicRivalTexture = dyntexture;
	}
	mPlayerGraphics->mReadyForRender = true;
}


void footballCraftApp::reloadNickNameTexture()
{
	mPlayerGraphics->mReadyForRender = false; 
	if (mNickTextureBuffer != NULL)
	{

		texture* dyntexture = new texture();
		dyntexture->setTextureID(fileManager::loadJPGTextureFromBuffer(mNickTextureBuffer, mNickTextureBufferSize));
		mPlayerGraphics->mPlayerModel->getMesh(0)->setTexture(1, dyntexture);
		mPlayerGraphics->mDynamicTexture = dyntexture;
		mNickTextureDirty = false;

	}
	mPlayerGraphics->mReadyForRender = true;
}

void footballCraftApp::surfaceCreated()
{
	
	mGui->onSurfaceCreated();
	
	mPlayerGraphics->restoreGPUDatas();

	reloadNickNameTexture();

	reloadRivalNickNameTexture();

	mGui->muLVPMatrix2 = glGetUniformLocation(mGui->mMenuModelFloor->getMesh(0)->mProgram, "uLVPMatrix2");
	mGui->muEyePos = glGetUniformLocation(mGui->mMenuModelFloor->getMesh(0)->mProgram, "uEyePos");
	mGui->muPropEyePos = glGetUniformLocation(mGui->mMenuModelTavan->getMesh(0)->mProgram, "uEyePos");
	mGui->muStaffsEyePos = glGetUniformLocation(mGui->mMenuModelStaffs->getMesh(0)->mProgram, "uEyePos");
	mGui->muWallsEyePos = glGetUniformLocation(mGui->mMenuModelWalls->getMesh(0)->mProgram, "uEyePos");

	mGui->refreshPictureTexture();

	if (mTimer->mImage != NULL)
		mTimer->load();

	mBall->mBalltextures[0] = fileManager::loadTexture("assets/textures/balltexture.jpg");
	mBall->mBalltextures[1] = fileManager::loadTexture("assets/textures/balltexture2.jpg");
	mBall->mBalltextures[2] = fileManager::loadTexture("assets/textures/balltexture3.jpg");

	mBall->uEyePos = glGetUniformLocation(mBall->mBallModel->getMesh(0)->mProgram, "uEyePos");

	mBall->mBallWayEffect->createGPUdatas();


	askForRate();

	mSurfaceDirty = false;
}


void footballCraftApp::prepareTournament()
{
	prepareStage(mCurrentStageIndex);
}



void footballCraftApp::prepareReplay()
{

	mBall->mBallPos.x = mBall->mBallPreviousPos.x = mShotCalculator->mReplayData->mReplayRawData.mBallPos.x;
	mBall->mBallPos.y = mBall->mBallPreviousPos.y = mShotCalculator->mReplayData->mReplayRawData.mBallPos.y;
	mBall->mBallPos.z = mBall->mBallPreviousPos.z = mShotCalculator->mReplayData->mReplayRawData.mBallPos.z;


	mSign->mSignYawAngle =	mShotCalculator->mReplayData->mReplayRawData.mSignYawAngle;
	mAim->mAimOffsetX = mShotCalculator->mReplayData->mReplayRawData.mAimOffsetX;
	mAim->mAimOffsetY = mShotCalculator->mReplayData->mReplayRawData.mAimOffsetY;
	mShotInputs->mShotPowerPercent= mShotCalculator->mReplayData->mReplayRawData.mShotPowerPercent;

	mCurrentLeftFoot = mShotCalculator->mReplayData->mReplayRawData.mLeftFoot;
	mCurrentShootType = mShotCalculator->mReplayData->mReplayRawData.mShootType;


	mCurrentShotPowerStars = mShotCalculator->mReplayData->mReplayRawData.mShotPowerStars;
	mCurrentSwerveStars = mShotCalculator->mReplayData->mReplayRawData.mSwerveStars;
	mCurrentPokerFaceStars = mShotCalculator->mReplayData->mReplayRawData.mPokerFaceStars;

	mCurrentKeeperSizeStars = mShotCalculator->mReplayData->mReplayRawData.mKeeperSizeStars;
	mCurrentKeeperSpeedStars = mShotCalculator->mReplayData->mReplayRawData.mKeeperSpeedStars;
	mCurrentKeeperAnticipitationStars = mShotCalculator->mReplayData->mReplayRawData.mKeeperAnticipitationStars;

	mPlayer->mShirtType = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mShirtType;
	mPlayer->mShortType = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mShortType;
	mPlayer->mSockType = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mSockType;
	mPlayer->mSkinType = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mSkinType;
	mPlayer->mHairType = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mHairType;
	mPlayer->mShoeType = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mShoeType;
	mPlayer->mBallType = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mBallType;

	// todo request texture from upper level
	if (mPlayer->mShirtNumber != mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mPlayerShirtNumber ||
		mPlayer->mNickName.compare(mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mPlayerNickName) != 0)
		mNickNameEditTextCheckRequest = 1;

	mPlayer->mShirtNumber = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mPlayerShirtNumber;
	mPlayer->mNickName = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mPlayerNickName;

	mPlayer->mShirtColor1 = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mShirtColor1;
	mPlayer->mShirtColor2 = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mShirtColor2;
	mPlayer->mShirtColor3 = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mShirtColor3;

	mPlayer->mShortColor1 = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mShortColor1;
	mPlayer->mShortColor2 = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mShortColor2;

	mPlayer->mSockColor1 = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mSockColor1;
	mPlayer->mSockColor2 = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mSockColor2;

	mPlayer->mHairColor1 = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mHairColor1;

	mCountry = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mCountry;
	mRivalCountry = mShotCalculator->mReplayData->mReplayRawData.mUserPlayerData.mRivalCountry;

	mGoalKeeper->mSize = 1.0f + float(mCurrentKeeperSizeStars) * 0.018f;
	mGoalKeeper->mSpeed = 0.9f + float(mCurrentKeeperSpeedStars) * 0.04f;



	mDefender->mShirtType = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mShirtType;
	mDefender->mShortType = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mShortType;
	mDefender->mSockType = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mSockType;

	mDefender->mShirtColor1 = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mShirtColor1;
	mDefender->mShirtColor2 = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mShirtColor2;
	mDefender->mShirtColor3 = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mShirtColor3;

	mDefender->mShortColor1 = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mShortColor1;
	mDefender->mShortColor2 = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mShortColor2;

	mDefender->mSockColor1 = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mSockColor1;
	mDefender->mSockColor2 = mShotCalculator->mReplayData->mReplayRawData.mDefenderReplayData.mSockColor2;



	mGoalKeeper->mShirtType = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mShirtType;
	mGoalKeeper->mShortType = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mShortType;
	mGoalKeeper->mSockType = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mSockType;

	mGoalKeeper->mShirtColor1 = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mShirtColor1;
	mGoalKeeper->mShirtColor2 = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mShirtColor2;
	mGoalKeeper->mShirtColor3 = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mShirtColor3;

	mGoalKeeper->mShortColor1 = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mShortColor1;
	mGoalKeeper->mShortColor2 = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mShortColor2;

	mGoalKeeper->mSockColor1 = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mSockColor1;
	mGoalKeeper->mSockColor2 = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mSockColor2;


	mGoalKeeper->mHairColor1 = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mHairColor1;

	mGoalKeeper->mShoeType = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mShoeType;
	mGoalKeeper->mHairType = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mHairType;
	mGoalKeeper->mSkinType = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperReplayData.mSkinType;



	mGoalKeeper->mPos = mShotCalculator->mReplayData->mReplayRawData.mGoalKeeperPos;


	mDefender->mPosList.clear();
	mDefender->mNumberOfDefenders = mShotCalculator->mReplayData->mReplayRawData.mNumberOfDefenders;

	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{

		mDefender->mPosList.push_back(mShotCalculator->mReplayData->mReplayRawData.mDefenderPoses[i]);
		mDefender->mCurrentTransforms[i].makeIdentity();
		mDefender->mCurrentTransforms[i].m[12] = mShotCalculator->mReplayData->mReplayRawData.mDefenderPoses[i].x;
		mDefender->mCurrentTransforms[i].m[13] = mShotCalculator->mReplayData->mReplayRawData.mDefenderPoses[i].y;
		mDefender->mCurrentTransforms[i].m[14] = mShotCalculator->mReplayData->mReplayRawData.mDefenderPoses[i].z;

		mDefender->mSizes[i] = mShotCalculator->mReplayData->mReplayRawData.mDefenderSizes[i];

		mDefender->mHairColors[i] = mShotCalculator->mReplayData->mReplayRawData.mHairColors1[i];

		mDefender->mShoeTypes[i] = mShotCalculator->mReplayData->mReplayRawData.mShoeTypes[i];
		mDefender->mHairTypes[i] = mShotCalculator->mReplayData->mReplayRawData.mHairTypes[i];
		mDefender->mSkinTypes[i] = mShotCalculator->mReplayData->mReplayRawData.mSkinTypes[i];

	}

	mMaxShotPower = 30.0f + mCurrentShotPowerStars * 1.25f; // max 30 - 42.5 pure, 30 - 45 with bonus
	mMaxShotSwerve = 24.0f - mCurrentSwerveStars * 1.2f; // max 24 - 12 pure, 24 - 9.6 with bous


	mBall->mBallHorizontalAngle = 0.0f;
	mBall->mBallVerticalAngle = 0.0f;
	mBall->mBallRollAngle = 0.0f;

	mMaxDecisionWaitTime = 1.0f + (float)(mCurrentPokerFaceStars) * 0.075f - (float)(mCurrentKeeperAnticipitationStars) * 0.075f;

	if(mMaxDecisionWaitTime < 0.0f)
		mMaxDecisionWaitTime = 0.0f;

	mDefender->calculateAngles(mBall->mBallPos);

	mSkinColorsChosen = true;

	mGameMode = NoGameMode;
	mReplayManager->mReplayShowCount = 0;
	mReplayManager->mReplayLoaded = true;
}




std::vector<vec3> footballCraftApp::generateTutorialPositions(int numdefs)
{
	std::vector<vec3> retposes;

	vec3 ballpos;

	ballpos.x = -0.075f;
	ballpos.y = mBall->mRadius;
	ballpos.z = 34.0f;

	retposes.push_back(ballpos);

	vec3 currentPos;


	// goal keeper
	currentPos = vec3(0.0, 0.0, (mSoccerField->mSoccerFieldLenght / 2.0f) - 0.5f );
	retposes.push_back(currentPos);


	// def poses

	for (int i = 0; i < numdefs; i++)
	{
		currentPos = vec3(2.0f, 0.0f, 48.0f );

		
		retposes.push_back(currentPos);
	}



	return retposes;
}

std::vector<vec3> footballCraftApp::generatePenaltyPositions(int numdefs)
{
	std::vector<vec3> retposes;

	vec3 ballpos;

	ballpos.x = -0.075f;
	ballpos.y = mBall->mRadius;
	ballpos.z = 42.2f;

	retposes.push_back(ballpos);

	vec3 currentPos;


	// goal keeper
	currentPos = vec3(0.0, 0.0, (mSoccerField->mSoccerFieldLenght / 2.0f) - 0.5f );
	retposes.push_back(currentPos);


	// def poses

	for (int i = 0; i < numdefs; i++)
	{
		currentPos = vec3(9.0f, 0.0f, 36.0f );

		if (i == 1)
			currentPos.x = 10.0f;
		if (i == 2)
			currentPos.x = -9.0f;

		retposes.push_back(currentPos);
	}



	return retposes;
}


std::vector<vec3> footballCraftApp::generateMixedPositions(int numdefs)
{
	std::vector<vec3> retposes;

	int r = rand() % 100;

	if (r < 2)
		retposes = generatePenaltyPositions(numdefs);
	else if (r < 10)
		retposes = generateWallKickPositions(numdefs);
	else 
		retposes = generateRandomShootsPositions(numdefs, 0.0f);

	return retposes;
}

std::vector<vec3> footballCraftApp::generateRandomShootsPositions(int numdefs, float distoffset, bool customoffset)
{
	std::vector<vec3> retposes;

	// ball pos
	vec3 ballpos;

	if (customoffset)
	{
		int rx = rand() % 100 - 50;
		int rz = rand() % 83 - 33;

	

		ballpos.x = 0.0f + 0.2f * (float)rx;
		ballpos.y = mBall->mRadius;
		ballpos.z = 28.7f - distoffset + 0.1f * (float)rz ;

	
	}
	else
	{
		int rx = rand() % 100 - 50;
		int rz = rand() % 80 - 40;

		ballpos.x = 0.0f + 0.3f * (float)rx;
		ballpos.y = mBall->mRadius;
		ballpos.z = 28.0f - distoffset + 0.2f * (float)rz ;

		int luckmegadistance = rand() % 100 ;
		if (luckmegadistance >= 90)
		{
			ballpos.z = mBall->mBallPreviousPos.z = 12.5f + 0.05f * (float)rz ;
		}
	}
	retposes.push_back(ballpos);

	// keeper pos
	vec3 currentPos;

	int sign = 1;
	if (ballpos.x < 0.0)
		sign = -1;

	int rgx = rand() % 60 - 30 + 30 * sign;
	int rgz = rand() % 100;
	currentPos.set(
		(float)(rgx) * 0.01f, 0.0, (mSoccerField->mSoccerFieldLenght / 2.0f) - 0.5f - ((float)rgz * 0.01));

	int luckasirtma = rand() % 100 ;
	if (luckasirtma >= 95 && ballpos.z < 30.0f)
	{
		int riz = rand() % 100;

		float add = (2.0f + 0.04f * (float)riz);
		currentPos.z -=  add;

		int ragx = rand() % 60 - 30;


		currentPos.x = (float)(ragx) * 0.01f + ballpos.x * (((mSoccerField->mSoccerFieldLenght / 2.0f) - currentPos.z) / ((mSoccerField->mSoccerFieldLenght / 2.0f) - ballpos.z));
	}


	retposes.push_back(currentPos);

	// defender pos


	for (int i = 0; i < numdefs; i++)
	{
		int rdx = rand() % 100 - 50;
		int rdz = rand() % 100;
		int iterator = 0;

		vec3 defpos;
		defpos.y = 0.0f;
		defpos.z = ballpos.z + 0.20f * (float)rdz;
		float ratio = (defpos.z - ballpos.z) / ( (mSoccerField->mSoccerFieldLenght / 2.0f) - ballpos.z );

		float xStart = (1.0f - ratio) * ballpos.x;
		defpos.x = xStart + 0.1f * (float)rdx;

		vec3 dif = defpos - ballpos;
		float len = dif.length();

		for (int j = 0; j < retposes.size(); j++)
		{
			if (j == 1)			
				continue;
			vec3 difdef = defpos - retposes[j];
			float lendef = difdef.length();
			if (j == 0)
				lendef /= 2.0f;
			if (lendef < len)
				len = lendef;
		}
		// buldummmmmmmmmmm
		while (((len < 6.0 || defpos.z > 50.0f) && iterator < 10000) || 
			((len < 2.0 || defpos.z > 50.0f) && iterator >= 10000) )
		{
			iterator ++;
			rdx = (rand() % 100) - 50;
			rdz = rand() % 100;


			defpos.y = 0.0f;
			defpos.z = ballpos.z + 0.20f * (float)rdz;
			float ratio = (defpos.z - ballpos.z) / ( (mSoccerField->mSoccerFieldLenght / 2.0f) - ballpos.z );

			float xStart = (1.0f - ratio) * ballpos.x;
			defpos.x = xStart + 0.1f * (float)rdx;

			dif = defpos - ballpos;
			len = dif.length();
			for (int j = 0; j < retposes.size(); j++)
			{
				if (j == 1)			
					continue;
				vec3 difdef = defpos - retposes[j];
				float lendef = difdef.length();
				if (j == 0)
					lendef /= 2.0f;
				if (lendef < len)
					len = lendef;
			}
		}


		retposes.push_back(defpos);
	}



	return retposes;
}


std::vector<vec3> footballCraftApp::generateWallKickPositions(int numdefs)
{
	std::vector<vec3> retposes;

	vec3 ballpos;

	int rx = rand() % 100 - 50;
	int rz = rand() % 75 - 50;
	ballpos.x = 0.0f + 0.3f * (float)rx;
	ballpos.y = mBall->mRadius;
	ballpos.z = 30.0f + 0.2f * (float)rz ;

	retposes.push_back(ballpos);

	vec3 currentPos;

	bool right = true;

	if(ballpos.x < 0.0f)
	{
		right = false;
	} 

	// goal keeper
	currentPos = vec3(0.8, 0.0, (mSoccerField->mSoccerFieldLenght / 2.0f) - 0.5f );
	if (right)
		currentPos = vec3(-0.8, 0.0, (mSoccerField->mSoccerFieldLenght / 2.0f) - 0.5f );
	retposes.push_back(currentPos);


	// def poses
	vec3 crosspos = vec3(-mSoccerField->mSoccerGoalWidth / 2.0f, mBall->mRadius, (mSoccerField->mSoccerFieldLenght / 2.0f));
	if (right)
		crosspos.x *= -1.0f;

	vec3 rayToGoalCross = crosspos - ballpos;
	rayToGoalCross.normalize();

	vec3 beginPos = ballpos + rayToGoalCross * 11.5;
	beginPos.y = 0.0f;


	for (int i = 0; i < numdefs; i++)
	{
		currentPos = beginPos;

		if (!right)
			currentPos.x += float(i) * 0.75f;
		else
			currentPos.x -= float(i) * 0.75f;

		retposes.push_back(currentPos);
	}



	return retposes;
}

void footballCraftApp::prepareTutorialMode()
{
	mShotInputs->buttonTurnLeft->mEnabled = false;
	mShotInputs->buttonTurnRight->mEnabled = false;
	mShotInputs->buttonOk->mEnabled = false;
	mShotInputs->imagePowerBack->mEnabled = false;
	mShotInputs->buttonAim->mEnabled = false;
	

	mCurrentTutorialStatus = TutorialStatusWelcome;
	mGameModeManager->mPreTutorialTimer = mGameModeManager->mTutorialTimer = 0.0f;

	stageRawData tempstage;

	mDefender->mNumberOfDefenders = 1;

	std::vector<vec3> generatedPoses = generateTutorialPositions(mDefender->mNumberOfDefenders);

	mBall->mBallPos.x = mBall->mBallPreviousPos.x = generatedPoses[0].x;
	mBall->mBallPos.y = mBall->mBallPreviousPos.y = generatedPoses[0].y;
	mBall->mBallPos.z = mBall->mBallPreviousPos.z = generatedPoses[0].z;


	bool createTextures = false;

	if (!mColorsChosen)
	{
		createTextures = true;
		mColorsChosen = true;

		std::stringstream ss;		
		ss << "assets/stages/58.stg";
		tempstage = loadStage(ss.str(),0); 

		mCountry = mProfile->mCountry;
		mRivalCountry = tempstage.mCountry;

		mTeamName = mProfile->mTeamName;
		mRivalTeamName = tempstage.mTeamName;

		

		mCurrentKeeperSizeStars = 1;
		mCurrentKeeperSpeedStars = 1;
		mCurrentKeeperAnticipitationStars = 2;

		mGoalKeeper->mSize = 1.0f + float(mCurrentKeeperSizeStars) * 0.018f;
		mGoalKeeper->mSpeed = 0.9f + float(mCurrentKeeperSpeedStars) * 0.04f;

		mDefender->mShirtType = tempstage.mDefenderReplayData.mShirtType;
		mDefender->mShortType = tempstage.mDefenderReplayData.mShortType;
		mDefender->mSockType = tempstage.mDefenderReplayData.mSockType;

		mDefender->mShirtColor1 = tempstage.mDefenderReplayData.mShirtColor1;
		mDefender->mShirtColor2 = tempstage.mDefenderReplayData.mShirtColor2;
		mDefender->mShirtColor3 = tempstage.mDefenderReplayData.mShirtColor3;

		mDefender->mShortColor1 = tempstage.mDefenderReplayData.mShortColor1;
		mDefender->mShortColor2 = tempstage.mDefenderReplayData.mShortColor2;

		mDefender->mSockColor1 = tempstage.mDefenderReplayData.mSockColor1;
		mDefender->mSockColor2 = tempstage.mDefenderReplayData.mSockColor2;


		mGoalKeeper->mShirtType = tempstage.mGoalKeeperReplayData.mShirtType;
		mGoalKeeper->mShortType = tempstage.mGoalKeeperReplayData.mShortType;
		mGoalKeeper->mSockType = tempstage.mGoalKeeperReplayData.mSockType;

		mGoalKeeper->mShirtColor1 = tempstage.mGoalKeeperReplayData.mShirtColor1;
		mGoalKeeper->mShirtColor2 = tempstage.mGoalKeeperReplayData.mShirtColor2;
		mGoalKeeper->mShirtColor3 = tempstage.mGoalKeeperReplayData.mShirtColor3;

		mGoalKeeper->mShortColor1 = tempstage.mGoalKeeperReplayData.mShortColor1;
		mGoalKeeper->mShortColor2 = tempstage.mGoalKeeperReplayData.mShortColor2;

		mGoalKeeper->mSockColor1 = tempstage.mGoalKeeperReplayData.mSockColor1;
		mGoalKeeper->mSockColor2 = tempstage.mGoalKeeperReplayData.mSockColor2;


		mGoalKeeper->mHairColor1 = tempstage.mGoalKeeperReplayData.mHairColor1;

		mGoalKeeper->mShoeType = tempstage.mGoalKeeperReplayData.mShoeType;
		mGoalKeeper->mHairType = tempstage.mGoalKeeperReplayData.mHairType;
		mGoalKeeper->mSkinType = tempstage.mGoalKeeperReplayData.mSkinType;

	}

	mGoalKeeper->mPos = generatedPoses[1];


	mDefender->mPosList.clear();


	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{
		vec3 defpos = generatedPoses[i + 2];

		mDefender->mPosList.push_back(defpos);
		mDefender->mCurrentTransforms[i].makeIdentity();
		mDefender->mCurrentTransforms[i].m[12] = defpos.x;
		mDefender->mCurrentTransforms[i].m[13] = defpos.y;
		mDefender->mCurrentTransforms[i].m[14] = defpos.z;



		if (!mSkinColorsChosen)
		{

			int size = rand() % 5 - 2;
			float sizef = (float)size / 100.0f + 1.0f;

			mDefender->mSizes[i] = sizef;

			mDefender->mHairColors[i] = tempstage.mHairColors1[i];

			mDefender->mShoeTypes[i] = tempstage.mShoeTypes[i];
			mDefender->mHairTypes[i] = tempstage.mHairTypes[i];
			mDefender->mSkinTypes[i] = tempstage.mSkinTypes[i];

		}

	}

	if (createTextures)
		createColorTextures(false);

	mSkinColorsChosen = true;

}


void footballCraftApp::prepareWallKick()
{

	stageRawData tempstage;

	std::vector<vec3> generatedPoses = generateWallKickPositions(mDefender->mNumberOfDefenders);

	mBall->mBallPos.x = mBall->mBallPreviousPos.x = generatedPoses[0].x;
	mBall->mBallPos.y = mBall->mBallPreviousPos.y = generatedPoses[0].y;
	mBall->mBallPos.z = mBall->mBallPreviousPos.z = generatedPoses[0].z;


	bool createTextures = false;

	if (!mColorsChosen)
	{
		createTextures = true;
		mColorsChosen = true;

		std::stringstream ss;		
		ss << "assets/stages/";
		ss << rand() % 60; 
		ss << ".stg";
		tempstage = loadStage(ss.str(),0); 

		mCountry = mProfile->mCountry;
		mRivalCountry = tempstage.mCountry;

		mTeamName = mProfile->mTeamName;
		mRivalTeamName = tempstage.mTeamName;

		mDefender->mNumberOfDefenders = 3;

		mCurrentKeeperSizeStars = 1 + mGameDifficulty * 2.51;
		mCurrentKeeperSpeedStars = 1 + mGameDifficulty * 3.51;
		mCurrentKeeperAnticipitationStars = 2 + mGameDifficulty * 3.01;

		mGoalKeeper->mSize = 1.0f + float(mCurrentKeeperSizeStars) * 0.018f;
		mGoalKeeper->mSpeed = 0.9f + float(mCurrentKeeperSpeedStars) * 0.04f;

		mDefender->mShirtType = tempstage.mDefenderReplayData.mShirtType;
		mDefender->mShortType = tempstage.mDefenderReplayData.mShortType;
		mDefender->mSockType = tempstage.mDefenderReplayData.mSockType;

		mDefender->mShirtColor1 = tempstage.mDefenderReplayData.mShirtColor1;
		mDefender->mShirtColor2 = tempstage.mDefenderReplayData.mShirtColor2;
		mDefender->mShirtColor3 = tempstage.mDefenderReplayData.mShirtColor3;

		mDefender->mShortColor1 = tempstage.mDefenderReplayData.mShortColor1;
		mDefender->mShortColor2 = tempstage.mDefenderReplayData.mShortColor2;

		mDefender->mSockColor1 = tempstage.mDefenderReplayData.mSockColor1;
		mDefender->mSockColor2 = tempstage.mDefenderReplayData.mSockColor2;


		mGoalKeeper->mShirtType = tempstage.mGoalKeeperReplayData.mShirtType;
		mGoalKeeper->mShortType = tempstage.mGoalKeeperReplayData.mShortType;
		mGoalKeeper->mSockType = tempstage.mGoalKeeperReplayData.mSockType;

		mGoalKeeper->mShirtColor1 = tempstage.mGoalKeeperReplayData.mShirtColor1;
		mGoalKeeper->mShirtColor2 = tempstage.mGoalKeeperReplayData.mShirtColor2;
		mGoalKeeper->mShirtColor3 = tempstage.mGoalKeeperReplayData.mShirtColor3;

		mGoalKeeper->mShortColor1 = tempstage.mGoalKeeperReplayData.mShortColor1;
		mGoalKeeper->mShortColor2 = tempstage.mGoalKeeperReplayData.mShortColor2;

		mGoalKeeper->mSockColor1 = tempstage.mGoalKeeperReplayData.mSockColor1;
		mGoalKeeper->mSockColor2 = tempstage.mGoalKeeperReplayData.mSockColor2;


		mGoalKeeper->mHairColor1 = tempstage.mGoalKeeperReplayData.mHairColor1;

		mGoalKeeper->mShoeType = tempstage.mGoalKeeperReplayData.mShoeType;
		mGoalKeeper->mHairType = tempstage.mGoalKeeperReplayData.mHairType;
		mGoalKeeper->mSkinType = tempstage.mGoalKeeperReplayData.mSkinType;

	}

	mGoalKeeper->mPos = generatedPoses[1];


	mDefender->mPosList.clear();


	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{
		vec3 defpos = generatedPoses[i + 2];

		mDefender->mPosList.push_back(defpos);
		mDefender->mCurrentTransforms[i].makeIdentity();
		mDefender->mCurrentTransforms[i].m[12] = defpos.x;
		mDefender->mCurrentTransforms[i].m[13] = defpos.y;
		mDefender->mCurrentTransforms[i].m[14] = defpos.z;



		if (!mSkinColorsChosen)
		{

			int size = rand() % 5 - 2;
			float sizef = (float)size / 100.0f + 1.01f;

			mDefender->mSizes[i] = sizef;

			mDefender->mHairColors[i] = tempstage.mHairColors1[i];

			mDefender->mShoeTypes[i] = tempstage.mShoeTypes[i];
			mDefender->mHairTypes[i] = tempstage.mHairTypes[i];
			mDefender->mSkinTypes[i] = tempstage.mSkinTypes[i];

		}

	}

	if (createTextures)
		createColorTextures(false);

	mSkinColorsChosen = true;
}

void footballCraftApp::prepareHitTargets()
{
	int rx = rand() % 100 - 50;
	int rz = rand() % 100 - 50;
	mBall->mBallPos.x = mBall->mBallPreviousPos.x = 0.0f + 0.3f * (float)rx;
	mBall->mBallPos.y = mBall->mBallPreviousPos.y = mBall->mRadius;
	mBall->mBallPos.z = mBall->mBallPreviousPos.z = 30.0f + 0.2f * (float)rz ;


	mRivalCountry = mCountry;

	mTargetModel->mAngle = 0.0f;
	mDefender->mNumberOfDefenders = 0;

	if (mGameDifficulty == 0)
	{
		int rtx = rand() % 100 - 50;
		float rtf = (float)rtx * 0.050;

		mTargetModel->mScale = 1.5f;
		mTargetModel->mPos.set(rtf, 0.75, 53.0);
	}
	if (mGameDifficulty == 1)
	{
		int rtx = rand() % 100 - 50;
		float rtf = (float)rtx * 0.0575;

		mTargetModel->mScale = 1.125f;
		mTargetModel->mPos.set(rtf, 1.25, 53.0);
	}
	if (mGameDifficulty == 2)
	{
		int rtx = rand() % 100 - 50;
		float rtf = (float)rtx * 0.065;

		mTargetModel->mScale = 0.75f;
		mTargetModel->mPos.set(rtf, 1.75, 53.0);
	}

	if (!mColorsChosen)
	{
		mColorsChosen = true;
		createColorTextures(true);
	}


}

void footballCraftApp::prepareOnlineMode()
{

	initNetworkInfo serverInitInfo = mUserInitNetworkInfo;
	if (!mUserIsServer)
	{
		serverInitInfo = mRivalInitNetworkInfo;
	}

	initNetworkInfo currentShootOwner =  mUserInitNetworkInfo;
	initNetworkInfo currentDefendOwner =  mRivalInitNetworkInfo;
	if (!mUserPlayerTurn)
	{
		currentShootOwner = mRivalInitNetworkInfo;
		currentDefendOwner =  mUserInitNetworkInfo;
	}


	mBall->mBallPos = mBall->mBallPreviousPos = serverInitInfo.mBallPoses[mMultiplayerCurrentShotIndex];
	mGoalKeeper->mPos = serverInitInfo.mKeeperPoses[mMultiplayerCurrentShotIndex];

	mDefender->mPosList.clear();
	mDefender->mNumberOfDefenders = 1;


	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{		
		vec3 defpos = serverInitInfo.mDefenderPoses[mMultiplayerCurrentShotIndex];

		mDefender->mPosList.push_back(defpos);
		mDefender->mCurrentTransforms[i].makeIdentity();
		mDefender->mCurrentTransforms[i].m[12] = defpos.x;
		mDefender->mCurrentTransforms[i].m[13] = defpos.y;
		mDefender->mCurrentTransforms[i].m[14] = defpos.z;	

		mDefender->mSizes[i] = 1.02f;

		mDefender->mHairColors[0] = currentDefendOwner.mUserPlayerData.mHairColor1;

		mDefender->mShoeTypes[0] = currentDefendOwner.mUserPlayerData.mShoeType;
		mDefender->mHairTypes[0] = currentDefendOwner.mUserPlayerData.mHairType;
		mDefender->mSkinTypes[0] = currentDefendOwner.mUserPlayerData.mSkinType;
	}

	mCurrentShootType = GenericShoot;

	mPlayer->mBallType = currentShootOwner.mUserPlayerData.mBallType;
	mPlayer->mNickName = currentShootOwner.mUserPlayerData.mPlayerNickName;
	mPlayer->mShirtNumber = currentShootOwner.mUserPlayerData.mPlayerShirtNumber;
	//mPlayer->mShoeType = currentShootOwner.mUserPlayerData.mShoeType; // gerek yok cizimin kendisinde var

	/// bundan sonrasi sut sahibi

	mCurrentKeeperSizeStars = currentDefendOwner.mKeeperSizeStars;
	mCurrentKeeperSpeedStars = currentDefendOwner.mKeeperSpeedStars;
	mCurrentKeeperAnticipitationStars = currentDefendOwner.mKeeperAnticipitationStars;

	mCurrentShotPowerStars = currentShootOwner.mShotPowerStars;
	mCurrentSwerveStars = currentShootOwner.mSwerveStars;
	mCurrentPokerFaceStars = currentShootOwner.mPokerFaceStars;

	mCountry = currentShootOwner.mUserPlayerData.mCountry;
	mRivalCountry = currentDefendOwner.mUserPlayerData.mCountry;

	mTeamName = currentShootOwner.mTeamName;
	mRivalTeamName = currentDefendOwner.mTeamName;



	mGoalKeeper->mSize = 1.0f + float(mCurrentKeeperSizeStars) * 0.018f;
	mGoalKeeper->mSpeed = 0.9f + float(mCurrentKeeperSpeedStars) * 0.04f;

	bool createTextures = false;

	if (!mColorsChosen)
	{
		createTextures = true;
		mColorsChosen = true;

		mGoalKeeper->mShirtType = 0;
		mGoalKeeper->mShortType = 0;
		mGoalKeeper->mSockType = 0;

		mGoalKeeper->mShirtColor1 = ivec3(40,40,40);
		mGoalKeeper->mShirtColor2 = ivec3(40,40,40);
		mGoalKeeper->mShirtColor3 = ivec3(40,40,40);

		mGoalKeeper->mShortColor1 = ivec3(40,40,40);
		mGoalKeeper->mShortColor2 = ivec3(40,40,40);

		mGoalKeeper->mSockColor1 = ivec3(40,40,40);
		mGoalKeeper->mSockColor2 = ivec3(40,40,40);

		mGoalKeeper->mHairColor1 = ivec3(60,55,42);

		mGoalKeeper->mShoeType = 0;
		mGoalKeeper->mHairType = 0;
		mGoalKeeper->mSkinType = 1;

		mDefender->mShirtType = currentDefendOwner.mUserPlayerData.mShirtType;
		mDefender->mShortType = currentDefendOwner.mUserPlayerData.mShortType;
		mDefender->mSockType = currentDefendOwner.mUserPlayerData.mSockType;

		mDefender->mShirtColor1 = currentDefendOwner.mUserPlayerData.mShirtColor1;
		mDefender->mShirtColor2 = currentDefendOwner.mUserPlayerData.mShirtColor2;
		mDefender->mShirtColor3 = currentDefendOwner.mUserPlayerData.mShirtColor3;

		mDefender->mShortColor1 = currentDefendOwner.mUserPlayerData.mShortColor1;
		mDefender->mShortColor2 = currentDefendOwner.mUserPlayerData.mShortColor2;

		mDefender->mSockColor1 = currentDefendOwner.mUserPlayerData.mSockColor1;
		mDefender->mSockColor2 = currentDefendOwner.mUserPlayerData.mSockColor2;

	}



	if (createTextures)
		createColorTextures(false); // aslinda true ama loading time eklemek icin acik

	mSkinColorsChosen = true;


}



void footballCraftApp::prepareSurvival()
{

	stageRawData tempstage;


	std::vector<vec3> generatedPoses = generateMixedPositions(mDefender->mNumberOfDefenders);

	mBall->mBallPos.x = mBall->mBallPreviousPos.x = generatedPoses[0].x;
	mBall->mBallPos.y = mBall->mBallPreviousPos.y = generatedPoses[0].y;
	mBall->mBallPos.z = mBall->mBallPreviousPos.z = generatedPoses[0].z;

	int totalstars = mSurvivalGoalCount / 3;

	int sizebonus = totalstars;
	int speedbonus = totalstars;
	int antibonus = totalstars;



	if (sizebonus > 7)
		sizebonus = 7;
	if (speedbonus > 9)
		speedbonus = 9;
	if (antibonus > 9)
		antibonus = 9;

	int newsize = 1 + sizebonus;
	int newspeed = 1 + speedbonus;
	int newanti = 1 + antibonus;

	if (mSurvivalGoalCount != 0 && newanti != mCurrentKeeperAnticipitationStars)
	{
		mShotInputs->mGoalKeeperUpgradedTimer = 3.0f;
	}

	mCurrentKeeperSizeStars = newsize;
	mCurrentKeeperSpeedStars = newspeed;
	mCurrentKeeperAnticipitationStars = newanti;

	bool createTextures = false;

	if (!mColorsChosen)
	{
		createTextures = true;
		mColorsChosen = true;

		std::stringstream ss;		
		ss << "assets/stages/";
		ss << rand() % 60; 
		ss << ".stg";
		tempstage = loadStage(ss.str(),0); 

		mCountry = mProfile->mCountry;
		mRivalCountry = tempstage.mCountry;

		mTeamName = mProfile->mTeamName;
		mRivalTeamName = tempstage.mTeamName;

		mDefender->mNumberOfDefenders = 3;



		mGoalKeeper->mSize = 1.0f + float(mCurrentKeeperSizeStars) * 0.018f;
		mGoalKeeper->mSpeed = 0.9f + float(mCurrentKeeperSpeedStars) * 0.04f;

		mDefender->mShirtType = tempstage.mDefenderReplayData.mShirtType;
		mDefender->mShortType = tempstage.mDefenderReplayData.mShortType;
		mDefender->mSockType = tempstage.mDefenderReplayData.mSockType;

		mDefender->mShirtColor1 = tempstage.mDefenderReplayData.mShirtColor1;
		mDefender->mShirtColor2 = tempstage.mDefenderReplayData.mShirtColor2;
		mDefender->mShirtColor3 = tempstage.mDefenderReplayData.mShirtColor3;

		mDefender->mShortColor1 = tempstage.mDefenderReplayData.mShortColor1;
		mDefender->mShortColor2 = tempstage.mDefenderReplayData.mShortColor2;

		mDefender->mSockColor1 = tempstage.mDefenderReplayData.mSockColor1;
		mDefender->mSockColor2 = tempstage.mDefenderReplayData.mSockColor2;


		mGoalKeeper->mShirtType = tempstage.mGoalKeeperReplayData.mShirtType;
		mGoalKeeper->mShortType = tempstage.mGoalKeeperReplayData.mShortType;
		mGoalKeeper->mSockType = tempstage.mGoalKeeperReplayData.mSockType;

		mGoalKeeper->mShirtColor1 = tempstage.mGoalKeeperReplayData.mShirtColor1;
		mGoalKeeper->mShirtColor2 = tempstage.mGoalKeeperReplayData.mShirtColor2;
		mGoalKeeper->mShirtColor3 = tempstage.mGoalKeeperReplayData.mShirtColor3;

		mGoalKeeper->mShortColor1 = tempstage.mGoalKeeperReplayData.mShortColor1;
		mGoalKeeper->mShortColor2 = tempstage.mGoalKeeperReplayData.mShortColor2;

		mGoalKeeper->mSockColor1 = tempstage.mGoalKeeperReplayData.mSockColor1;
		mGoalKeeper->mSockColor2 = tempstage.mGoalKeeperReplayData.mSockColor2;


		mGoalKeeper->mHairColor1 = tempstage.mGoalKeeperReplayData.mHairColor1;

		mGoalKeeper->mShoeType = tempstage.mGoalKeeperReplayData.mShoeType;
		mGoalKeeper->mHairType = tempstage.mGoalKeeperReplayData.mHairType;
		mGoalKeeper->mSkinType = tempstage.mGoalKeeperReplayData.mSkinType;

	}

	mGoalKeeper->mPos = generatedPoses[1];


	mDefender->mPosList.clear();


	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{
		vec3 defpos = generatedPoses[i + 2];

		mDefender->mPosList.push_back(defpos);
		mDefender->mCurrentTransforms[i].makeIdentity();
		mDefender->mCurrentTransforms[i].m[12] = defpos.x;
		mDefender->mCurrentTransforms[i].m[13] = defpos.y;
		mDefender->mCurrentTransforms[i].m[14] = defpos.z;



		if (!mSkinColorsChosen)
		{

			int size = rand() % 5 - 2;
			float sizef = (float)size / 100.0f + 1.01f;

			mDefender->mSizes[i] = sizef;

			mDefender->mHairColors[i] = tempstage.mHairColors1[i];

			mDefender->mShoeTypes[i] = tempstage.mShoeTypes[i];
			mDefender->mHairTypes[i] = tempstage.mHairTypes[i];
			mDefender->mSkinTypes[i] = tempstage.mSkinTypes[i];

		}

	}

	if (createTextures)
		createColorTextures(false);

	mSkinColorsChosen = true;

	mShotInputs->resreshSurvivalComps();

}



void footballCraftApp::prepareCustomDistance()
{



	stageRawData tempstage;

	float offset = 10.0f * (float)mGameDistanceDifficulty;

	std::vector<vec3> generatedPoses = generateRandomShootsPositions(mDefender->mNumberOfDefenders, offset, true);

	mBall->mBallPos.x = mBall->mBallPreviousPos.x = generatedPoses[0].x;
	mBall->mBallPos.y = mBall->mBallPreviousPos.y = generatedPoses[0].y;
	mBall->mBallPos.z = mBall->mBallPreviousPos.z = generatedPoses[0].z;


	bool createTextures = false;

	if (!mColorsChosen)
	{
		createTextures = true;
		mColorsChosen = true;

		std::stringstream ss;		
		ss << "assets/stages/";
		ss << rand() % 60; 
		ss << ".stg";
		tempstage = loadStage(ss.str(),0); 

		mCountry = mProfile->mCountry;
		mRivalCountry = tempstage.mCountry;

		mTeamName = mProfile->mTeamName;
		mRivalTeamName = tempstage.mTeamName;

		mDefender->mNumberOfDefenders = 3;

		mCurrentKeeperSizeStars = 1 + mGameDifficulty * 2.51;
		mCurrentKeeperSpeedStars = 1 + mGameDifficulty * 3.51;
		mCurrentKeeperAnticipitationStars = 2 + mGameDifficulty * 3.01;

		mGoalKeeper->mSize = 1.0f + float(mCurrentKeeperSizeStars) * 0.018f;
		mGoalKeeper->mSpeed = 0.9f + float(mCurrentKeeperSpeedStars) * 0.04f;

		mDefender->mShirtType = tempstage.mDefenderReplayData.mShirtType;
		mDefender->mShortType = tempstage.mDefenderReplayData.mShortType;
		mDefender->mSockType = tempstage.mDefenderReplayData.mSockType;

		mDefender->mShirtColor1 = tempstage.mDefenderReplayData.mShirtColor1;
		mDefender->mShirtColor2 = tempstage.mDefenderReplayData.mShirtColor2;
		mDefender->mShirtColor3 = tempstage.mDefenderReplayData.mShirtColor3;

		mDefender->mShortColor1 = tempstage.mDefenderReplayData.mShortColor1;
		mDefender->mShortColor2 = tempstage.mDefenderReplayData.mShortColor2;

		mDefender->mSockColor1 = tempstage.mDefenderReplayData.mSockColor1;
		mDefender->mSockColor2 = tempstage.mDefenderReplayData.mSockColor2;


		mGoalKeeper->mShirtType = tempstage.mGoalKeeperReplayData.mShirtType;
		mGoalKeeper->mShortType = tempstage.mGoalKeeperReplayData.mShortType;
		mGoalKeeper->mSockType = tempstage.mGoalKeeperReplayData.mSockType;

		mGoalKeeper->mShirtColor1 = tempstage.mGoalKeeperReplayData.mShirtColor1;
		mGoalKeeper->mShirtColor2 = tempstage.mGoalKeeperReplayData.mShirtColor2;
		mGoalKeeper->mShirtColor3 = tempstage.mGoalKeeperReplayData.mShirtColor3;

		mGoalKeeper->mShortColor1 = tempstage.mGoalKeeperReplayData.mShortColor1;
		mGoalKeeper->mShortColor2 = tempstage.mGoalKeeperReplayData.mShortColor2;

		mGoalKeeper->mSockColor1 = tempstage.mGoalKeeperReplayData.mSockColor1;
		mGoalKeeper->mSockColor2 = tempstage.mGoalKeeperReplayData.mSockColor2;


		mGoalKeeper->mHairColor1 = tempstage.mGoalKeeperReplayData.mHairColor1;

		mGoalKeeper->mShoeType = tempstage.mGoalKeeperReplayData.mShoeType;
		mGoalKeeper->mHairType = tempstage.mGoalKeeperReplayData.mHairType;
		mGoalKeeper->mSkinType = tempstage.mGoalKeeperReplayData.mSkinType;

	}

	mGoalKeeper->mPos = generatedPoses[1];


	mDefender->mPosList.clear();


	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{
		vec3 defpos = generatedPoses[i + 2];

		mDefender->mPosList.push_back(defpos);
		mDefender->mCurrentTransforms[i].makeIdentity();
		mDefender->mCurrentTransforms[i].m[12] = defpos.x;
		mDefender->mCurrentTransforms[i].m[13] = defpos.y;
		mDefender->mCurrentTransforms[i].m[14] = defpos.z;



		if (!mSkinColorsChosen)
		{

			int size = rand() % 5 - 2;
			float sizef = (float)size / 100.0f + 1.01f;

			mDefender->mSizes[i] = sizef;

			mDefender->mHairColors[i] = tempstage.mHairColors1[i];

			mDefender->mShoeTypes[i] = tempstage.mShoeTypes[i];
			mDefender->mHairTypes[i] = tempstage.mHairTypes[i];
			mDefender->mSkinTypes[i] = tempstage.mSkinTypes[i];

		}

	}

	if (createTextures)
		createColorTextures(false);

	mSkinColorsChosen = true;

}
void footballCraftApp::prepareFreeShots()
{



	stageRawData tempstage;

	float offset = 4.0f * mGameDifficulty;

	std::vector<vec3> generatedPoses = generateRandomShootsPositions(mDefender->mNumberOfDefenders, offset);

	mBall->mBallPos.x = mBall->mBallPreviousPos.x = generatedPoses[0].x;
	mBall->mBallPos.y = mBall->mBallPreviousPos.y = generatedPoses[0].y;
	mBall->mBallPos.z = mBall->mBallPreviousPos.z = generatedPoses[0].z;


	bool createTextures = false;

	if (!mColorsChosen)
	{
		createTextures = true;
		mColorsChosen = true;

		std::stringstream ss;		
		ss << "assets/stages/";
		ss << rand() % 60; 
		ss << ".stg";
		tempstage = loadStage(ss.str(),0); 

		mCountry = mProfile->mCountry;
		mRivalCountry = tempstage.mCountry;

		mTeamName = mProfile->mTeamName;
		mRivalTeamName = tempstage.mTeamName;

		mDefender->mNumberOfDefenders = 3;

		mCurrentKeeperSizeStars = 1 + mGameDifficulty * 2.51;
		mCurrentKeeperSpeedStars = 1 + mGameDifficulty * 3.51;
		mCurrentKeeperAnticipitationStars = 2 + mGameDifficulty * 3.01;

		mGoalKeeper->mSize = 1.0f + float(mCurrentKeeperSizeStars) * 0.018f;
		mGoalKeeper->mSpeed = 0.9f + float(mCurrentKeeperSpeedStars) * 0.04f;

		mDefender->mShirtType = tempstage.mDefenderReplayData.mShirtType;
		mDefender->mShortType = tempstage.mDefenderReplayData.mShortType;
		mDefender->mSockType = tempstage.mDefenderReplayData.mSockType;

		mDefender->mShirtColor1 = tempstage.mDefenderReplayData.mShirtColor1;
		mDefender->mShirtColor2 = tempstage.mDefenderReplayData.mShirtColor2;
		mDefender->mShirtColor3 = tempstage.mDefenderReplayData.mShirtColor3;

		mDefender->mShortColor1 = tempstage.mDefenderReplayData.mShortColor1;
		mDefender->mShortColor2 = tempstage.mDefenderReplayData.mShortColor2;

		mDefender->mSockColor1 = tempstage.mDefenderReplayData.mSockColor1;
		mDefender->mSockColor2 = tempstage.mDefenderReplayData.mSockColor2;


		mGoalKeeper->mShirtType = tempstage.mGoalKeeperReplayData.mShirtType;
		mGoalKeeper->mShortType = tempstage.mGoalKeeperReplayData.mShortType;
		mGoalKeeper->mSockType = tempstage.mGoalKeeperReplayData.mSockType;

		mGoalKeeper->mShirtColor1 = tempstage.mGoalKeeperReplayData.mShirtColor1;
		mGoalKeeper->mShirtColor2 = tempstage.mGoalKeeperReplayData.mShirtColor2;
		mGoalKeeper->mShirtColor3 = tempstage.mGoalKeeperReplayData.mShirtColor3;

		mGoalKeeper->mShortColor1 = tempstage.mGoalKeeperReplayData.mShortColor1;
		mGoalKeeper->mShortColor2 = tempstage.mGoalKeeperReplayData.mShortColor2;

		mGoalKeeper->mSockColor1 = tempstage.mGoalKeeperReplayData.mSockColor1;
		mGoalKeeper->mSockColor2 = tempstage.mGoalKeeperReplayData.mSockColor2;


		mGoalKeeper->mHairColor1 = tempstage.mGoalKeeperReplayData.mHairColor1;

		mGoalKeeper->mShoeType = tempstage.mGoalKeeperReplayData.mShoeType;
		mGoalKeeper->mHairType = tempstage.mGoalKeeperReplayData.mHairType;
		mGoalKeeper->mSkinType = tempstage.mGoalKeeperReplayData.mSkinType;

	}

	mGoalKeeper->mPos = generatedPoses[1];


	mDefender->mPosList.clear();


	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{
		vec3 defpos = generatedPoses[i + 2];

		mDefender->mPosList.push_back(defpos);
		mDefender->mCurrentTransforms[i].makeIdentity();
		mDefender->mCurrentTransforms[i].m[12] = defpos.x;
		mDefender->mCurrentTransforms[i].m[13] = defpos.y;
		mDefender->mCurrentTransforms[i].m[14] = defpos.z;



		if (!mSkinColorsChosen)
		{

			int size = rand() % 5 - 2;
			float sizef = (float)size / 100.0f + 1.01f;

			mDefender->mSizes[i] = sizef;

			mDefender->mHairColors[i] = tempstage.mHairColors1[i];

			mDefender->mShoeTypes[i] = tempstage.mShoeTypes[i];
			mDefender->mHairTypes[i] = tempstage.mHairTypes[i];
			mDefender->mSkinTypes[i] = tempstage.mSkinTypes[i];

		}

	}

	if (createTextures)
		createColorTextures(false);

	mSkinColorsChosen = true;

}

void footballCraftApp::refreshNewStage()
{
	int rstage = mProfile->mLastPlayedStageNumber % ((MAX_MAPS * 3) - 2);
	int rdif = mProfile->mLastPlayedStageNumber / ((MAX_MAPS * 3) - 2);
	std::stringstream ss;		
	ss << "assets/stages/";
	ss << rstage; 
	ss << ".stg";
	mCurrentStage = loadStage(ss.str(), rdif);
	prepareStage(0, false);

}

stageRawData footballCraftApp::loadStage(std::string filename, int difficulty)
{
	stageRawData stage;


	int len;
	unsigned char* fileBuffer = fileManager::GetFileBuffer(filename.c_str(), &len);

	if (fileBuffer != NULL)
	{
		int chunk;
		int size;

		chunk = fileBuffer[0] + 256 * fileBuffer[1];
		size = fileBuffer[4] + 256 * fileBuffer[5];
		if (chunk != 744)
		{
			LOGE("corrupted stage file %s, chunk %i", filename.c_str(), chunk);
			return stage;
		}

		size_t cursor = 8;
		stage.deserialize(fileBuffer, &cursor);

	}
	else
	{
		LOGE("no stage file %s", filename.c_str());
	}

	LOGE("returning deserialize");

	stage.mDifficulty = difficulty;

	return stage;

}

void footballCraftApp::saveStage(stageRawData stage, std::string filename)
{
	FILE* file = fopen(filename.c_str(),"wb");

	if (file != NULL)
	{
		int chunk = 744;


		fwrite(&chunk, sizeof(int), 1, file);

		size_t stagesize = stage.getSerializedSize();
		int size = stagesize;
		unsigned char* data = new unsigned char[stagesize];
		size_t cursor = 0;

		fwrite(&size, sizeof(int), 1, file);

		stage.serialize(data, &cursor);

		fwrite(data, sizeof(unsigned char), stagesize, file);

		fflush(file);
		fclose(file);

		delete [] data;
	}

}

void footballCraftApp::prepareStage(int index, bool createTextures)
{
	stageRawData currentStage = mCurrentStage;

	mBall->mBallPos = mBall->mBallPreviousPos = currentStage.mBallPos[index];
	mGoalKeeper->mPos = currentStage.mGoalKeeperPos[index];

	mDefender->mPosList.clear();
	mDefender->mNumberOfDefenders = currentStage.mNumberOfDefenders;


	mCurrentShootType = currentStage.mShootType[index];

	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{		
		vec3 defpos = currentStage.mDefenderPoses[i][index];

		mDefender->mPosList.push_back(defpos);
		mDefender->mCurrentTransforms[i].makeIdentity();
		mDefender->mCurrentTransforms[i].m[12] = defpos.x;
		mDefender->mCurrentTransforms[i].m[13] = defpos.y;
		mDefender->mCurrentTransforms[i].m[14] = defpos.z;	
	}

	currentStage.mKeeperSizeStars += currentStage.mDifficulty * 2;
	currentStage.mKeeperSpeedStars += currentStage.mDifficulty * 3;
	currentStage.mKeeperAnticipitationStars += currentStage.mDifficulty * 3;

	currentStage.mShotPowerStars += currentStage.mDifficulty * 3;
	currentStage.mSwerveStars += currentStage.mDifficulty * 3;
	currentStage.mPokerFaceStars += currentStage.mDifficulty * 3;

	if (index != 0)
	{
		return;
	}

	mCurrentKeeperSizeStars = currentStage.mKeeperSizeStars;
	mCurrentKeeperSpeedStars = currentStage.mKeeperSpeedStars;
	mCurrentKeeperAnticipitationStars = currentStage.mKeeperAnticipitationStars;

	mCountry = mProfile->mCountry;
	mRivalCountry = currentStage.mCountry;

	mTeamName = mProfile->mTeamName;
	mRivalTeamName = currentStage.mTeamName;



	mGoalKeeper->mSize = 1.0f + float(mCurrentKeeperSizeStars) * 0.018f;
	mGoalKeeper->mSpeed = 0.9f + float(mCurrentKeeperSpeedStars) * 0.04f;


	if (!mColorsChosen)
	{
		mColorsChosen = true;


		mDefender->mShirtType = currentStage.mDefenderReplayData.mShirtType;
		mDefender->mShortType = currentStage.mDefenderReplayData.mShortType;
		mDefender->mSockType = currentStage.mDefenderReplayData.mSockType;

		mDefender->mShirtColor1 = currentStage.mDefenderReplayData.mShirtColor1;
		mDefender->mShirtColor2 = currentStage.mDefenderReplayData.mShirtColor2;
		mDefender->mShirtColor3 = currentStage.mDefenderReplayData.mShirtColor3;

		mDefender->mShortColor1 = currentStage.mDefenderReplayData.mShortColor1;
		mDefender->mShortColor2 = currentStage.mDefenderReplayData.mShortColor2;

		mDefender->mSockColor1 = currentStage.mDefenderReplayData.mSockColor1;
		mDefender->mSockColor2 = currentStage.mDefenderReplayData.mSockColor2;


		mGoalKeeper->mShirtType = currentStage.mGoalKeeperReplayData.mShirtType;
		mGoalKeeper->mShortType = currentStage.mGoalKeeperReplayData.mShortType;
		mGoalKeeper->mSockType = currentStage.mGoalKeeperReplayData.mSockType;

		mGoalKeeper->mShirtColor1 = currentStage.mGoalKeeperReplayData.mShirtColor1;
		mGoalKeeper->mShirtColor2 = currentStage.mGoalKeeperReplayData.mShirtColor2;
		mGoalKeeper->mShirtColor3 = currentStage.mGoalKeeperReplayData.mShirtColor3;

		mGoalKeeper->mShortColor1 = currentStage.mGoalKeeperReplayData.mShortColor1;
		mGoalKeeper->mShortColor2 = currentStage.mGoalKeeperReplayData.mShortColor2;

		mGoalKeeper->mSockColor1 = currentStage.mGoalKeeperReplayData.mSockColor1;
		mGoalKeeper->mSockColor2 = currentStage.mGoalKeeperReplayData.mSockColor2;

		mGoalKeeper->mHairColor1 = currentStage.mGoalKeeperReplayData.mHairColor1;

		mGoalKeeper->mShoeType = currentStage.mGoalKeeperReplayData.mShoeType;
		mGoalKeeper->mHairType = currentStage.mGoalKeeperReplayData.mHairType;
		mGoalKeeper->mSkinType = currentStage.mGoalKeeperReplayData.mSkinType;

	}




	for (int i = 0; i < mDefender->mNumberOfDefenders; i++)
	{					

		mDefender->mSizes[i] = currentStage.mDefenderSizes[i];


		mDefender->mHairColors[i] = currentStage.mHairColors1[i];

		mDefender->mShoeTypes[i] = currentStage.mShoeTypes[i];
		mDefender->mHairTypes[i] = currentStage.mHairTypes[i];
		mDefender->mSkinTypes[i] = currentStage.mSkinTypes[i];

	}

	if (createTextures)
	{
		if (!mPlayedLastLevel || currentStage.mCountry.compare("DD") != 0)
			createColorTextures(false);
		else
			LOGE("last stage loading optimized");
	}

	mSkinColorsChosen = true;
}

matrix footballCraftApp::calculatePlayerShootOffsetTransform(bool fromreplay)
{
	float angle = atan2(mBall->mBallPos.x, (mSoccerField->mSoccerFieldLenght / 2.0f) - mBall->mBallPos.z);

	matrix matPlayer;
	float totalAngle = -3.14f + angle - mSign->mSignYawAngle * 0.017;
	if (fromreplay)
		totalAngle = -3.14f + angle - mShotCalculator->mReplayData->mReplayRawData.mSignYawAngle * 0.017;

	matPlayer.rotateY(totalAngle);

	float moveBackOffset = -0.0f;
	if (mPlayer->mActiveAnimation != PlayerMoveBack)
	{
		moveBackOffset = 0.0f;
	}

	vec3 hitoffset(0.14f, 0.0f, 1.435f + moveBackOffset );
	if (mShotCalculator->mReplayData->mReplayRawData.mLeftFoot == 1 && fromreplay)
		hitoffset.set(-0.14f, 0.0f, 1.435f + moveBackOffset);
	else if (mCurrentLeftFoot == 1 && !fromreplay)
		hitoffset.set(-0.14f, 0.0f, 1.435f + moveBackOffset);

	hitoffset = mathUtil::transformVec3(hitoffset, matPlayer);

	matPlayer.m[12] = mBall->mBallPos.x + hitoffset.x;
	matPlayer.m[13] = 0.0f;
	matPlayer.m[14] = mBall->mBallPos.z + hitoffset.z;

	return matPlayer;
}

void footballCraftApp::startPlay()
{
	LOGE("start playe geldim");
	mActionAnimStarted = false;
	mActionStartOffset = 0.0f; 
	mActionSoundPlayed = false;
	mActionSoundPlayed2 = false;

	mSoccerField->mNetAnimationTime = 0.0f;
	mBall->mFirstTouchSoccerGoalIndex = -1;

	mGameModeManager->mWaitTimer = 0.0f;
	mGameModeManager->mLightenTimer = 0.0f;

	mSign->mSignYawAngle = 0.0f;
	mAim->mAimOffsetX = 0.0f;
	mAim->mAimOffsetY = -0.0f;
	mShotInputs->mShotPowerPercent = 50.0f;


	mBall->mBallHorizontalAngle = 0.0f;
	mBall->mBallVerticalAngle = 0.0f;
	mBall->mBallRollAngle = 0.0f;

	if (!mGameResourcesLoaded)
	{
		loadGameResources();
	}

	mCurrentLeftFoot = mProfile->mLeftFoot;
	if (mProfile->mLeftFoot == 1)
	{
		mShotInputs->chooseLeftFoot();
	}
	else
	{
		mShotInputs->chooseRightFoot();
	}

	mCurrentShootType = GenericShoot;
	if (mGameMode == WallKickMode)
		mCurrentShootType = FreeKick;

	engine::getInstance()->mRenderer->mSlowMotion = false;

	mGoalKeeper->mActiveAnimation = GoalKeeperIdle1;
	mGoalKeeper->mAnimationTime = 0.0f;
	mGoalKeeper->mActiveAnimationState = transformable::PLAY;

	for (int i = 0; i < MAXDEFENDERS; i++)
	{
		int rtime = rand() % 100;
		mDefender->mActiveAnimations[i] = PlayerIdle3;
		mDefender->mAnimationTimes[i] = rtime;;
		mDefender->mActiveAnimationStates[i] = transformable::PLAY; // pause idi
	}

	float w = engine::getInstance()->mRenderer->mWidth;
	float h = engine::getInstance()->mRenderer->mHeight;



	float ww2 = (0.16f * h) / w;
	mShotInputs->imagePowerFront->resize(0.02f  , 0.2f + ((100.0f - mShotInputs->mShotPowerPercent) / 100.0f) * 0.75f , ww2 , 0.75f  * (mShotInputs->mShotPowerPercent / 100.0f) );

	mDefender->mNumberOfDefenders = 3;

	if (mGameMode == TournamentMode)
		prepareTournament();
	if (mGameMode == WallKickMode)
		prepareWallKick();
	if (mGameMode == HitTargetsMode)
		prepareHitTargets();
	if (mGameMode == FreeShotsMode)
		prepareFreeShots();
	if (mGameMode == CustonDistanceMode)
		prepareCustomDistance();
	
	if (mGameMode == SurvivalMode)
		prepareSurvival();	
	if (mGameMode == OnlineMode)
		prepareOnlineMode();
	if (mGameMode == TutorialMode)
		prepareTutorialMode();
	

	mMaxShotPower = 30.0f + mCurrentShotPowerStars * 1.25f; // max 30 - 42,5 pure, 30 - 45 with bonus
	mMaxShotSwerve = 24.0f - mCurrentSwerveStars * 1.2f; // max 24 - 12 pure, 24 - 9.6 with bous

	mMaxDecisionWaitTime = 1.0f + (float)(mCurrentPokerFaceStars) * 0.075f - (float)(mCurrentKeeperAnticipitationStars) * 0.075f;

	if(mMaxDecisionWaitTime < 0.0f)
		mMaxDecisionWaitTime = 0.0f;


	mBall->mCurrentBallPos.x = mBall->mBallPreviousPos.x = mBall->mBallPos.x;
	mBall->mCurrentBallPos.y = mBall->mBallPreviousPos.y = mBall->mBallPos.y;
	mBall->mCurrentBallPos.z = mBall->mBallPreviousPos.z = mBall->mBallPos.z;

	mBall-> mPreviousDifLen = 0.0f;

	mDefender->calculateAngles(mBall->mBallPos);

	float angle = atan2(mBall->mBallPos.x, (mSoccerField->mSoccerFieldLenght / 2.0f) - mBall->mBallPos.z);


	//fov shot decide
	mEngine->mRenderer->mScene->getCamera()->changeProjectionMatrix(24.0f, mEngine->mRenderer->mRatio, 1.0f, 250.0f);

	vec3 from, to, up;

	from.x =  mBall->mBallPos.x + sin(angle) * (1.8f + mBall->mDepthOffset);  
	from.y =  0.35f + mBall->mHeightOffset;
	from.z =  mBall->mBallPos.z - cos(angle) * (1.8f + mBall->mDepthOffset);

	to.x =  mBall->mBallPos.x;  
	to.y =  0.35f + mBall->mHeightOffset;
	to.z =  mBall->mBallPos.z;


	mEngine->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,		
		to.x, to.y, to.z,
		0,1,0);



	mPlayer->mActiveAnimation = PlayerIdle2;
	mPlayer->mAnimationTime = 0.0f;




	mPlayer->mCurrentTransform = calculatePlayerShootOffsetTransform(); // bu bir


	/*matrix matSign;
	matSign.rotateY(-angle);
	matSign.m[12] = mBall->mBallPos.x + sin(angle) * (mBall->mDepthOffset);
	matSign.m[13] = mBall->mBallPos.y + 0.12f + mBall->mHeightOffset;
	matSign.m[14] = mBall->mBallPos.z - cos(angle) * (mBall->mDepthOffset);
	mSign->mSignModel->setTransform(matSign);*/

	matrix matAim;
	matAim.rotateY(-angle);
	matAim.m[12] = mBall->mBallPos.x + sin(angle) * (0.11f + mBall->mDepthOffset);
	matAim.m[13] = mBall->mBallPos.y  + mBall->mHeightOffset;
	matAim.m[14] = mBall->mBallPos.z - cos(angle) * (0.11f + mBall->mDepthOffset);
	mAim->mAimModel->setTransform(matAim);


	mGoalKeeper->mInterpolateCount = 0;
	mGoalKeeper->mInterpolateIndexId = -1;
	mGoalKeeper->mFid = 0;

	mTimer->mEnabled = true;
	mTimer->mTime = 0.0f;
	mTimer->mTimeLimit = 60.0f - mGameDifficulty * 10.0f;

	if (mGameMode == OnlineMode)
		mTimer->mTimeLimit = 22.0f;

	mEngine->mRenderer->resetTiming();

	disableMenu();

	mGameStatus = ShotDecideStatus;

	if (mGameMode == OnlineMode && !mUserPlayerTurn)
	{
		mGameStatus = ShotWatchStatus;

		mShootConnectionWaitTimer = 40.0f;

		mEngine->mRenderer->mScene->getCamera()->changeProjectionMatrix(30.0f, mEngine->mRenderer->mRatio, 1.0f, 250.0f);

		vec3 from, to, up;
		from.x =  mBall->mBallPos.x + sin(angle) * 8.0f;  
		from.y =  2.1f;
		from.z =  mBall->mBallPos.z - cos(angle) * 8.0f;

		to.x =  mBall->mBallPos.x;  
		to.y =  1.4f;
		to.z =  mBall->mBallPos.z;

		mEngine->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,
			to.x, to.y, to.z,
			0,1,0);
	}

	renderer::getInstance()->mClearColor[0] = 8.0f / 255.0f;
	renderer::getInstance()->mClearColor[1] = 13.0f / 255.0f;
	renderer::getInstance()->mClearColor[2] =  21.0f / 255.0f;

	mShotInputs->updateTeamNames();

	if (!engine::getInstance()->mSoundManager->isSoundPlaying(7))
	{
		engine::getInstance()->mSoundManager->playSound(7);
		if (!mPlayedLastLevel || mCurrentStage.mCountry.compare("DD") != 0 || mGameMode != TournamentMode)
			engine::getInstance()->mSoundManager->playSound(10);
	}

	mBall->mGoalEffectTimer = -1.0f;

}

void footballCraftApp::enableMenu()
{
	renderer::getInstance()->mScene->mSkyBoxEnabled = true;
	if (profileRepository::getDeviceQuality() == 0) // best quality
		renderer::getInstance()->mRenderShadows = true;
	else
		renderer::getInstance()->mRenderShadows = false;

	mPlayer->mActiveAnimation = PlayerIdle1;
	mPlayer->mAnimationTime = 0.0f;
	mPlayer->mActiveAnimationState = transformable::PLAY;


	if (!mShowMatchResult && !engine::getInstance()->mSoundManager->isSoundPlaying(13) && mGameStatus != NoStatus)
		engine::getInstance()->mSoundManager->playSound(13);
	mGameStatus = MenuStatus;

	mEngine->mRenderer->mScene->getCamera()->changeProjectionMatrix(40.0f, mEngine->mRenderer->mRatio, 1.0f, 250.0f);


	refreshMenuCamera();

	mEngine->mRenderer->mScene->mLightDirection.set(0.45, -0.7, 0.35);

	mEngine->mRenderer->mScene->mAmbient = 0.6f;

	renderer::getInstance()->mClearColor[0] = 0.0f;
	renderer::getInstance()->mClearColor[1] = 0.0f;
	renderer::getInstance()->mClearColor[2] = 0.0f;

	
}


void footballCraftApp::onSensorChanged(touchManager* tm)
{
}

void footballCraftApp::renderPreBuffers()
{

	if (mGameStatus == MenuStatus)
	{
		vec3 lDir = renderer::getInstance()->mScene->mLightDirection;

		lDir.normalize();

		vec3 pos;
		pos.set(0,0,0);
		renderer::getInstance()->mShadowMap->mLightView.lookAt(pos - lDir * 20.0, pos, vec3(0,1,0));
#ifdef EXPORT_SHADOW_MAP
		renderer::getInstance()->mShadowMap->mLightProj.makeOrtho(20.0f, 20.0f, 0.1f, 50.0f);
#else
		renderer::getInstance()->mShadowMap->mLightProj.makeOrtho(5.5f, 5.5f, 0.1f, 50.0f);
#endif
		mPlayerGraphics->mPlayerModel->renderShadow(engine::getInstance()->mRenderer->mScene->getCamera(),
			engine::getInstance()->mRenderer->mScene->mLightDirection);

		if (mPlayer->mHairType != 0)
		{
			animationSet* anSetGk = mPlayerGraphics->mPlayerModel->getAnimation(mPlayerGraphics->mPlayerModel->getMesh(0)->getActiveAnimationId());
			if (anSetGk != NULL)
			{
				float* transforms = anSetGk->getActiveTransforms();

				matrix mat;
				for (int i = 0; i < 16; i++)
				{
					mat.m[i] = transforms[2 * 16 + i];
				}

				mPlayerGraphics->mHairModels[mPlayer->mHairType - 1]->setTransform(mPlayerGraphics->mPlayerModel->getTransform()* mat);
				mPlayerGraphics->mHairModels[mPlayer->mHairType - 1]->renderShadow(engine::getInstance()->mRenderer->mScene->getCamera(),
					engine::getInstance()->mRenderer->mScene->mLightDirection);

			}
		}

		mBall->mBallModel->renderShadow(engine::getInstance()->mRenderer->mScene->getCamera(),
			engine::getInstance()->mRenderer->mScene->mLightDirection);

		mGui->preRender();
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void footballCraftApp::setOwnerNetworkId(std::string val)
{

	mOwnerNetworkId = val;

	mUserInitNetworkInfo.mPlayerNetworkId = mOwnerNetworkId;
	mUserShotConfirmNetworkInfo.mPlayerNetworkId = mOwnerNetworkId;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void footballCraftApp::processNetwork()
{
	if (mRivalInitNetworkInfo.mPlayerNetworkId.compare("null") != 0)
	{
		// maybe this is the second message
		if (mGameStatus == WaitingNetworkStatus)
		{
			labelAutoMatchTimer->mVisible = false;
			mLoadType = GameLoading;
			mGameStatus = LoadingStatus;
			engine::getInstance()->renderCountOfInitialImage = 0;
			disableMenu();

			mMatchNetworkDataReady = true;


			mUserIsServer = false;
			mUserPlayerTurn = false;
			if (mUserInitNetworkInfo.mPlayerNetworkId.compare(mRivalInitNetworkInfo.mPlayerNetworkId) <  0)
			{
				mUserIsServer = true;
				mUserPlayerTurn = true;
			}

			// bu sadece cizim icin
			mMultiPlayer->mBallType = mRivalInitNetworkInfo.mUserPlayerData.mBallType;
			mMultiPlayer->mHairColor1 = mRivalInitNetworkInfo.mUserPlayerData.mHairColor1;
			mMultiPlayer->mHairType = mRivalInitNetworkInfo.mUserPlayerData.mHairType;
			mMultiPlayer->mNickName = mRivalInitNetworkInfo.mUserPlayerData.mPlayerNickName;
			mMultiPlayer->mShirtColor1 = mRivalInitNetworkInfo.mUserPlayerData.mShirtColor1;
			mMultiPlayer->mShirtColor2 = mRivalInitNetworkInfo.mUserPlayerData.mShirtColor2;
			mMultiPlayer->mShirtColor3 = mRivalInitNetworkInfo.mUserPlayerData.mShirtColor3;
			mMultiPlayer->mShirtNumber = mRivalInitNetworkInfo.mUserPlayerData.mPlayerShirtNumber;
			mMultiPlayer->mShirtType = mRivalInitNetworkInfo.mUserPlayerData.mShirtType;
			mMultiPlayer->mShoeType = mRivalInitNetworkInfo.mUserPlayerData.mShoeType;
			mMultiPlayer->mSkinType = mRivalInitNetworkInfo.mUserPlayerData.mSkinType;
			mMultiPlayer->mShortColor1 = mRivalInitNetworkInfo.mUserPlayerData.mShortColor1;
			mMultiPlayer->mShortColor2 = mRivalInitNetworkInfo.mUserPlayerData.mShortColor2;
			mMultiPlayer->mShortType = mRivalInitNetworkInfo.mUserPlayerData.mShortType;
			mMultiPlayer->mSockColor1 = mRivalInitNetworkInfo.mUserPlayerData.mSockColor1;
			mMultiPlayer->mSockColor2 = mRivalInitNetworkInfo.mUserPlayerData.mSockColor2;
			mMultiPlayer->mSockType = mRivalInitNetworkInfo.mUserPlayerData.mSockType;
			mMultiPlayer->mTeamName = mRivalInitNetworkInfo.mTeamName;



		}
	}

	if (mGameMode == OnlineMode && mGameStatus == ShotWatchStatus &&
		mRivalShotConfirmNetworkInfo.mPlayerNetworkId.compare("null") != 0 &&
		mRivalShotConfirmNetworkInfo.mShootIndex == mMultiplayerCurrentShotIndex &&
		!mUserPlayerTurn)
	{
		LOGE("Multiplayer mShotConfirmed true");
		mShotConfirmed = true;
	}



}

void footballCraftApp::postProcessNetwork()
{
	for (int i = 0; i < mProfilePictures.size(); i++)
	{		
		if (mProfilePictures[i].mAvatarTexture == NULL && mProfilePictures[i].mTextureBufferSize > 0 && mProfilePictures[i].mTextureBuffer != NULL)
		{
			LOGE("TRYING TO LOAD AVATAR TEXTURE");

			mProfilePictures[i].mAvatarTexture = new texture;
			mProfilePictures[i].mAvatarTexture->setTextureID(fileManager::loadJPGTextureFromBuffer(mProfilePictures[i].mTextureBuffer, mProfilePictures[i].mTextureBufferSize));
			mProfilePictures[i].mAvatarTexture->setTextureName("networkname");
			mProfilePictures[i].mAvatarTexture->mDirty = false;

		}

	}

}


bool footballCraftApp::canResume()
{
	return true;
}

void footballCraftApp::resume()
{
	LOGE("bekledigim resume fonksiyonu aktif");
	if (mSnapShotReplay == 2)
	{
		mSnapShotReplay = 0;

		renderer::getInstance()->mSlowMotion = false;
		renderer::getInstance()->mSuperSlowMotion = false;
		mPlayer->getPropertiesFromProfile();
		mMenuWanted = gui::BestGoalsMenu;
		mShowAds = false; 
		exitMatch();
	}
}

bool footballCraftApp::phyCanStep()
{
	return true;
}

void footballCraftApp::setSurfaceDirty()
{
	mSurfaceDirty = true;

	if (mPlayerGraphics != NULL)
	{
		if (mPlayerGraphics->bitmapTypes != NULL)
		{
			mPlayerGraphics->bitmapTypes->textureId = 0;
		}
		if (mPlayerGraphics->bitmapParts1 != NULL)
		{
			mPlayerGraphics->bitmapParts1->textureId = 0;
		}
		if (mPlayerGraphics->bitmapParts2 != NULL)
		{
			mPlayerGraphics->bitmapParts2->textureId = 0;
		}
		if (mPlayerGraphics->bitmapDetail != NULL)
		{
			mPlayerGraphics->bitmapDetail->textureId = 0;
		}
		if (mPlayerGraphics->defTexture != NULL)
		{
			mPlayerGraphics->defTexture->textureId = 0;
		}

		if (mPlayerGraphics->mPlayerModel != NULL)
		{
			mPlayerGraphics->mPlayerModel->getMesh(0)->setTextureName(0, "assets/textures/template.png");
			mPlayerGraphics->mPlayerModel->getMesh(0)->setTextureName(1, "assets/textures/template.png");
			mPlayerGraphics->mPlayerModel->getMesh(0)->setTextureName(2, "assets/textures/shirtadress.png");
			mPlayerGraphics->mPlayerModel->getMesh(0)->setTextureName(3, "assets/textures/template.png");
			mPlayerGraphics->mPlayerModel->getMesh(0)->setTextureName(4, "assets/textures/template.png");
			mPlayerGraphics->mPlayerModel->getMesh(0)->setTextureName(5, "assets/textures/template.png");

			mPlayerGraphics->mPlayerModel->getMesh(0)->mTextureCount = 6;
		}


	}

	if (mGui != NULL)
	{
		if (mGui->bitmapPicture != NULL)
		{
			mGui->bitmapPicture->textureId = 0;
		}
	}

	if (renderer::getInstance()->mShadowMap != NULL)
	{
		for (int i = 0; i < 4; i++)
		{
			renderer::getInstance()->mShadowMap->mLineImages[i]->mProgram = 0;
		}

	}

	

}

void footballCraftApp::disableMenu()
{
	renderer::getInstance()->mScene->mSkyBoxEnabled = false;
	renderer::getInstance()->mRenderShadows = false;
	mGui->disableCurrentMenu();	


	mPlayer->mActiveAnimation = PlayerIdle2; // :)
	mPlayer->mActiveAnimationState = transformable::STOP;


	mEngine->mRenderer->mScene->mLightDirection.set(-0.55, -0.6, 0.6);

	//mEngine->mRenderer->mScene->mLightDirection.set(0.45, -0.7, 0.35);

	mEngine->mRenderer->mScene->mAmbient = 0.45f;

	engine::getInstance()->mSoundManager->pauseSound(13);

	//shaderDB::setPostEffectValues(0.27, 1.2, 0.7);
}



void footballCraftApp::loadGameResources()
{
	if (!mGameResourcesLoaded)
	{
		mGoalKeeper->load();

		mLoadingPercent = 12;

		mDefender->load();

		mLoadingPercent = 25;

		mSign->load();

		mLoadingPercent = 37;



		mLoadingPercent = 50;

		mSoccerField->load();

		mLoadingPercent = 62;

		mTimer->load();
		mScoreBoard->load();

		mLoadingPercent = 75;

		mAim->load();
		mTargetModel->load();


		mLoadingPercent = 87;

		mShotInputs->load();


		mLoadingPercent = 100;

		mGameResourcesLoaded = true;

		
	}

	mLoadingPercent = 100;

}



void footballCraftApp::createColorTextures(bool onlyPlayer)
{
	if (mRivalCountry.compare("DD") == 0)
	{
		mPlayedLastLevel = true;
	}
	else
	{
		mPlayedLastLevel = false;
	}
	LOGE("createColorTextures ENTERED!");

	std::string countryFile = "assets/flagtextures/" + mCountry + ".bmp";
	std::string rivalcountryFile = "assets/flagtextures/" + mRivalCountry + ".bmp";

	/*if (mSoccerField->mFrontFlagModel->getMesh(0)->getTexture(0)->getTextureID() > 0)
	{
	GLuint id = mSoccerField->mFrontFlagModel->getMesh(0)->getTexture(0)->getTextureID();
	glDeleteTextures( 1, &id);
	fileManager::removeTexturefromCache(countryFile.c_str());
	}*/
	mSoccerField->mFrontFlagModel->getMesh(0)->setTexture(0, fileManager::loadTexture(countryFile.c_str()));
	/*if (mSoccerField->mBackFlagModel->getMesh(0)->getTexture(0)->getTextureID() > 0)
	{
	GLuint id = mSoccerField->mBackFlagModel->getMesh(0)->getTexture(0)->getTextureID();
	glDeleteTextures( 1, &id);
	fileManager::removeTexturefromCache(countryFile.c_str());
	}*/
	mSoccerField->mBackFlagModel->getMesh(0)->setTexture(0, fileManager::loadTexture(countryFile.c_str()));

	/*if (mSoccerField->mFrontFlagDepModel->getMesh(0)->getTexture(0)->getTextureID() > 0)
	{
	GLuint id = mSoccerField->mFrontFlagDepModel->getMesh(0)->getTexture(0)->getTextureID();
	glDeleteTextures( 1, &id );
	fileManager::removeTexturefromCache(rivalcountryFile.c_str());
	}*/
	mSoccerField->mFrontFlagDepModel->getMesh(0)->setTexture(0, fileManager::loadTexture(rivalcountryFile.c_str()));

	/*if (mSoccerField->mBackFlagDepModel->getMesh(0)->getTexture(0)->getTextureID() > 0)
	{
	GLuint id = mSoccerField->mBackFlagDepModel->getMesh(0)->getTexture(0)->getTextureID();
	glDeleteTextures( 1, &id );
	fileManager::removeTexturefromCache(rivalcountryFile.c_str());
	}*/
	mSoccerField->mBackFlagDepModel->getMesh(0)->setTexture(0, fileManager::loadTexture(rivalcountryFile.c_str()));

	mPlayerGraphics->createColorTextures(onlyPlayer);

}

void footballCraftApp::onTouchDown(touchManager* tm)
{
	if(mGamePaused)
		return;

#if defined(IS_IOS)
    if (mGameStatus == MenuStatus && mGui->mCurrentMenuEnum == gui::PlayMenu)
    {
        if (!engine::getInstance()->mSoundManager->isSoundPlaying(13))
        {
            engine::getInstance()->mSoundManager->playSound(13);
        }
    }
    
#endif

}

void footballCraftApp::refreshMenuCamera()
{

	float dist = 4.6f;
	vec3 from, to, up;
	from.x =  0.1 + (cos(mathUtil::degreesToRadians(mMenuYaw)) * cos(mathUtil::degreesToRadians(mMenuPitch)) ) * dist;  
	from.y =  sin(mathUtil::degreesToRadians(mMenuPitch)) * dist;
	from.z =  (sin(mathUtil::degreesToRadians(mMenuYaw)) * cos(mathUtil::degreesToRadians(mMenuPitch))) * dist;

	to.x =  0.1f;  
	to.y =  0.9f;
	to.z =  0.0f;


	mEngine->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,		
		to.x, to.y, to.z,
		0,1,0);

}

void footballCraftApp::onTouchMove(touchManager* tm)
{
	if(mGamePaused)
		return;


	for (int i = 0; i < 4; i++)
	{
		if (tm->mTouchPid[i] >= 0)
		{
			if (mGameStatus == MenuStatus)
			{
				if (!tm->mTouchOnComponent[i])
				{
					mMenuAutoRotateTimer = 5.0;

					mMenuYaw -= 0.5f * tm->mDeltaX[i];
					if (mMenuYaw > 360)
						mMenuYaw -= 360;
					if (mMenuYaw < 0)
						mMenuYaw += 360;

					mMenuPitch += 0.5f * tm->mDeltaY[i];
					if (mMenuPitch > 45)
						mMenuPitch = 45;
					if (mMenuPitch < 5)
						mMenuPitch = 5;

					refreshMenuCamera();
				}
			}
		}
	}
}

void footballCraftApp::onTouchUp(touchManager* tm)
{
	if(mGamePaused)
		return;
}
