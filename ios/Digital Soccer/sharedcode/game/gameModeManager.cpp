
#include "gameModeManager.h"
#include "footballCraftApp.h"
#include "maps.h"
#include "../msA/Graphics/shaderDB.h"


gameModeManager::gameModeManager()
{
	mWaitTimer = 0.0f;
	mGoalCount = 0;
	mRivalGoalCount = 0;
	mLightenScreen = false;
	mLightenTimer = 0.0f;
}

void gameModeManager::update()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (app->mGameStatus == footballCraftApp::ShotStartedStatus || (app->mGameStatus == footballCraftApp::ReplayStartedStatus && app->mReplayManager->mGoodGoalReplayFinished) || app->mReplayStoppedByUser)
	{
		float index = app->mShotLifeTime * 100.0f;

		if (app->mReplayStoppedByUser && app->mGameStatus != footballCraftApp::ReplayStartedStatus)
			index = 0;

		if((index >= app->mShotCalculator->mReplayData->mBallWayList.size() - 1.5f && app->mReplayManager->mGoodGoalReplayFinished) || app->mReplayStoppedByUser)
		{

			mLightenScreen = false;
			mWaitTimer += engine::getInstance()->mRenderer->mDeltaTime;
			if (app->mReplayStoppedByUser)
				mWaitTimer += engine::getInstance()->mRenderer->mDeltaTime;


			float factor = (0.5f - mWaitTimer) * 2.0f;

			factor = mathUtil::abs(factor);
			if (factor < 0.0f)
				factor = 0.0f;
			if (factor > 1.0f)
				factor = 1.0f;

			shaderDB::setScreenFactor(factor);


			if (mWaitTimer >= 0.5f)
			{
				mLightenScreen = true;
				if (app->mGameMode == footballCraftApp::TournamentMode)
				{

					app->mCurrentStageIndex ++;
					if (app->mCurrentStageIndex % 5 != 0 && app->mCurrentStage.mCountry.compare("DD") != 0)
					{
						app->startPlay();

						int r = rand() %100;


						int plusbonus = (app->mProfile->mKeeperSizeStars +
							app->mProfile->mKeeperSpeedStars +
							app->mProfile->mKeeperAnticipitationStars) * 1.7;


						int minusbonus = (app->mCurrentStage.mShotPowerStars +
							app->mCurrentStage.mSwerveStars +
							app->mCurrentStage.mPokerFaceStars) * 1.7;

						int goalepsilon = 50 + plusbonus - minusbonus;

						int rstage = app->mProfile->mLastPlayedStageNumber % ((MAX_MAPS * 3) - 2);
						int rdif = app->mProfile->mLastPlayedStageNumber / ((MAX_MAPS * 3) - 2);

						//3 -> 5
						//11 -> 18
						//19 -> 32
						if (rstage <= 14)
						{
							if (mRivalGoalCount == 2)
								goalepsilon += 20 + rdif * 12; // 65 civari
							if (mRivalGoalCount == 3)
								goalepsilon += 45 + rdif * 12; // 90 civari
						}
						else if (rstage <= 29) //+ 2
						{			
							if (mRivalGoalCount == 2) // 45 civari
								goalepsilon += rdif * 12; 
							if (mRivalGoalCount == 3) //80
								goalepsilon += 35 + rdif * 12; 
						}
						else if (rstage <= 44) //+ 2
						{			
							if (mRivalGoalCount == 3) // 65 civari
								goalepsilon += 25 + rdif * 12;
						}
						if (r > goalepsilon)
							mRivalGoalCount ++;
					}
					else
					{
						if (mGoalCount > mRivalGoalCount)
						{
							if (app->mProfile->mLastPlayedStageNumber == app->mProfile->mUnlockedStageNumber)
							{
								app->mProfile->mUnlockedStageNumber ++;
								app->mProfile->mLastPlayedStageNumber = app->mProfile->mUnlockedStageNumber;

								if (app->mProfile->mUnlockedStageNumber > MAX_STAGES + 1)
								{
									app->mProfile->mUnlockedStageNumber = MAX_STAGES + 1;
								}
								if (app->mProfile->mLastPlayedStageNumber > MAX_STAGES )
								{
									app->mProfile->mLastPlayedStageNumber = MAX_STAGES ;
								}
								app->updateAchivementStatus();
							}
							else
							{
								app->mProfile->mLastPlayedStageNumber ++;	
								if (app->mProfile->mLastPlayedStageNumber > MAX_STAGES )
								{
									app->mProfile->mLastPlayedStageNumber = MAX_STAGES ;
								}
							}

							app->mProfile->saveProfile();

						}

						engine::getInstance()->mSoundManager->playSound(15);

						renderer::getInstance()->mSlowMotion = false;
						renderer::getInstance()->mSuperSlowMotion = false;
						app->mReplayManager->mGoodGoalReplayFinished = true;
						app->mMatchScreen->updatePostGame();
						app->mShowMatchResult = true;
						app->exitMatch();

					}
				}
				if (app->mGameMode == footballCraftApp::OnlineMode)
				{
					if (!app->mUserPlayerTurn && app->mUserIsServer)
					{
						app->mMultiplayerCurrentShotIndex ++;
						app->mUserPlayerTurn = true;
					}
					else if (app->mUserPlayerTurn && app->mUserIsServer)
					{
						app->mUserPlayerTurn = false;
					}
					else if (app->mUserPlayerTurn && !app->mUserIsServer)
					{
						app->mMultiplayerCurrentShotIndex ++;
						app->mUserPlayerTurn = false;
					}
					else if (!app->mUserPlayerTurn && !app->mUserIsServer)
					{
						app->mUserPlayerTurn = true;
					}


					if (app->mMultiplayerCurrentShotIndex < 5)
						app->startPlay();
					else
					{
						if (mGoalCount > mRivalGoalCount)
						{
							app->mProfile->mOnlineMedals += 3;
							app->mProfile->mOnlineWins ++;
						}
						else if (mGoalCount == mRivalGoalCount)
							app->mProfile->mOnlineMedals += 1;

						app->updateAchivementStatus();

						app->mProfile->saveProfile();


						engine::getInstance()->mSoundManager->playSound(15);


						renderer::getInstance()->mSlowMotion = false;
						renderer::getInstance()->mSuperSlowMotion = false;
						app->mReplayManager->mGoodGoalReplayFinished = true;
						app->mMatchScreen->updateOnlinePostGame();
						app->mShowMatchResult = true;
						app->exitMatch();
						app->reqDisconnect = 1;

					}
				}

				if (app->mGameMode == footballCraftApp::TutorialMode)
				{
					if (app->mGameMode == footballCraftApp::TutorialMode)
					{
						
						app->mProfile->mPlayedTutorial = 1;
						renderer::getInstance()->mSlowMotion = false;
						renderer::getInstance()->mSuperSlowMotion = false;
						app->mReplayManager->mGoodGoalReplayFinished = true;	
						app->mShowAds = false;
						app->exitMatch();
						app->mProfile->saveProfile();

						app->mShotInputs->buttonTurnLeft->mEnabled = true;
						app->mShotInputs->buttonTurnRight->mEnabled = true;
						app->mShotInputs->buttonOk->mEnabled = true;
						app->mShotInputs->imagePowerBack->mEnabled = true;
						app->mShotInputs->buttonAim->mEnabled = true;
					}
				}
				if (app->mGameMode == footballCraftApp::WallKickMode)
				{
					app->startPlay();
				}
				if (app->mGameMode == footballCraftApp::HitTargetsMode)
				{
					app->startPlay();
				}
				if (app->mGameMode == footballCraftApp::FreeShotsMode)
				{
					app->startPlay();
				}
				if (app->mGameMode == footballCraftApp::CustonDistanceMode)
				{
					app->startPlay();
				}
				if (app->mGameMode == footballCraftApp::SurvivalMode)
				{
					if (app->mShotCalculator->mReplayData->mShotEndRegion != SoccerGoalRegion)
					{
						app->mRemainingShoots--;
					}
					else
					{
						app->mSurvivalGoalCount ++;						
						if (app->mSurvivalGoalCount > app->mProfile->mBestSurvivalScore)
						{
							app->mProfile->mBestSurvivalScore = app->mSurvivalGoalCount;
							app->updateAchivementStatus();
							app->mProfile->saveProfile();
						}
					}
					if (app->mRemainingShoots > 0)					
						app->startPlay();
					else
					{
						renderer::getInstance()->mSlowMotion = false;
						renderer::getInstance()->mSuperSlowMotion = false;
						app->mReplayManager->mGoodGoalReplayFinished = true;												
						app->exitMatch();
					}
				}


				if (app->mReplayStoppedByUser)
				{
					app->mReplayStoppedByUser = false;
					engine::getInstance()->mSoundManager->stopSound(6);
				}



			}
		}
	}
	else if(mLightenScreen)
	{
		mLightenTimer += engine::getInstance()->mRenderer->mDeltaTime;


		float factor =  mLightenTimer * 2.0f;
		factor = mathUtil::abs(factor);
		if (factor < 0.0f)
			factor = 0.0f;
		if (factor > 1.0f)
			factor = 1.0f;

		shaderDB::setScreenFactor(factor);



		if (mLightenTimer > 0.5f)
		{
			mLightenTimer = 0.0f;
			mLightenScreen = false;
		}
	}

	if (app->mGameMode == footballCraftApp::TutorialMode)
	{
		if (app->mGameStatus == footballCraftApp::ShotDecideStatus)
		{
			float middlescore = (app->mShotInputs->buttonSkipTutorial->mLeft + app->mShotInputs->buttonSkipTutorial->mWidth) + (app->mShotInputs->buttonLeftFoot->mLeft - (app->mShotInputs->buttonSkipTutorial->mLeft + app->mShotInputs->buttonSkipTutorial->mWidth)) * 0.5f;
			mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

			mTutorialTimer += renderer::getInstance()->mDeltaTime;

			if (mTutorialTimer >= 1.25 && mPreTutorialTimer < 1.25)
			{
				app->mShotInputs->panelTutorialBack->mVisible = true;	
				app->mShotInputs->labelTutorialInfo->mVisible = true;
				engine::getInstance()->mSoundManager->playSound(14);
			}


			if (mTutorialTimer >= 6.0 && mPreTutorialTimer < 6.0)
			{
				app->mShotInputs->panelTutorialBack->mVisible = false;	
				app->mShotInputs->labelTutorialInfo->mVisible = false;
				app->mShotInputs->buttonSkipTutorial->setColor(vec4(1,1,1,1));

			}

			if (mTutorialTimer >= 6.5 && mPreTutorialTimer < 6.5)
			{
				engine::getInstance()->mSoundManager->playSound(14);
				app->mShotInputs->panelTutorialBack->mVisible = true;	
				app->mShotInputs->labelTutorialInfo->mVisible = true;

				std::vector<std::string> linest;
				linest.push_back("Hold down turn left button");
				linest.push_back("until shooting direction");
				linest.push_back("shows the left crossbar.");

				
				men->refreshLabel(app->mShotInputs->labelTutorialInfo, middlescore, 0.06, linest);

				app->mCurrentTutorialStatus = footballCraftApp::TutorialStatusTurn;

				app->mShotInputs->buttonTurnLeft->mEnabled = true;
					
			}

			if (mTutorialTimer >= 1.25 && mTutorialTimer < 6.0)
			{
				int itime = mTutorialTimer * 2;

				if (itime % 2 == 0)				
					app->mShotInputs->buttonSkipTutorial->setColor(vec4(1,1,1,1));

				else
					app->mShotInputs->buttonSkipTutorial->setColor(vec4(1.5,1.5,1.5,1));

			}

			if (app->mCurrentTutorialStatus == footballCraftApp::TutorialStatusTurn)
			{
				int itime = mTutorialTimer * 2;

				if (itime % 2 == 0)
				{
					app->mShotInputs->buttonTurnLeft->getTexture(0)->mTextureID = app->mShotInputs->imageTempLeftGlow->getTexture(0)->mTextureID;

				}
				else
					app->mShotInputs->buttonTurnLeft->getTexture(0)->mTextureID = app->mShotInputs->buttonTurnLeft->mDownTextureID;


				if (app->mSign->mSignYawAngle < -10.5)
				{
					app->mShotInputs->buttonTurnLeft->mEnabled = false;
					app->mShotInputs->buttonTurnLeft->mDown = false;
					app->mShotInputs->buttonTurnLeft->mPressed = false;
					app->mShotInputs->buttonTurnLeft->mPid = -1;
					app->mShotInputs->buttonTurnLeft->mStateChanged = true;
					
					app->mShotInputs->buttonAim->mEnabled = true;
					app->mShotInputs->buttonTurnLeft->getTexture(0)->mTextureID = app->mShotInputs->buttonTurnLeft->mDisabledTextureID;
					app->mSign->mSignYawAngle = -11.0;
					app->mCurrentTutorialStatus = footballCraftApp::TutorialStatusBallPoint;

					engine::getInstance()->mSoundManager->playSound(14);
					app->mShotInputs->panelTutorialBack->mVisible = true;	
					app->mShotInputs->labelTutorialInfo->mVisible = true;

					std::vector<std::string> linest;
					linest.push_back("Now drag your finger on");
					linest.push_back("the red area to move kick");
					linest.push_back("point on blinking target.");

					float wtp = (0.2 * 2.4) / renderer::getInstance()->mRatio;
					men->refreshLabel(app->mShotInputs->labelTutorialInfo, middlescore, 0.06, linest);

					app->mShotInputs->buttonAim->getTexture(0)->mTextureID = app->mShotInputs->buttonAim->mDownTextureID;


				}
			}

			if (app->mCurrentTutorialStatus == footballCraftApp::TutorialStatusBallPoint)
			{
				app->mAim->mSecondaryMat = app->mAim->calculateTransform(30.0, -28.5, app->mSoccerField->mSoccerFieldLenght, app->mBall->mBallPos);

				if (mathUtil::abs(app->mAim->mAimOffsetX - 30.0) < 8.0f && mathUtil::abs(app->mAim->mAimOffsetY + 28.5) < 8.0f)
				{	
					app->mShotInputs->buttonAim->mEnabled = false;
					app->mShotInputs->buttonAim->mDown = false;
					app->mShotInputs->buttonAim->mPressed = false;
					app->mShotInputs->buttonAim->mPid = -1;
					app->mShotInputs->buttonAim->mStateChanged = true;

					app->mShotInputs->imagePowerBack->mEnabled = true;

					app->mShotInputs->buttonAim->getTexture(0)->mTextureID = app->mShotInputs->buttonAim->mDisabledTextureID;

					app->mCurrentTutorialStatus = footballCraftApp::TutorialStatusPower;
					app->mShotInputs->imageShootPowerImlec->mVisible = true;

					app->mAim->mAimOffsetX = 30.0;
					app->mAim->mAimOffsetY = -28.500000;

					engine::getInstance()->mSoundManager->playSound(14);
					app->mShotInputs->panelTutorialBack->mVisible = true;	
					app->mShotInputs->labelTutorialInfo->mVisible = true;

					std::vector<std::string> linest;
					linest.push_back("Now drag your finger on");
					linest.push_back("the power bar to adjust");
					linest.push_back("your shoot power.");

					float wtp = (0.2 * 2.4) / renderer::getInstance()->mRatio;
					men->refreshLabel(app->mShotInputs->labelTutorialInfo, middlescore, 0.06, linest);
				}

			}

			if (app->mCurrentTutorialStatus == footballCraftApp::TutorialStatusPower)
			{
				float pTime = mTutorialTimer / 2;
				int itime = pTime;
				float ftime = pTime - itime;

				app->mShotInputs->imageShootPowerImlec->mTop = 0.525 -  0.375 * ftime;
				app->mShotInputs->imageShootPowerImlec->resize(app->mShotInputs->imageShootPowerImlec->mLeft,
					app->mShotInputs->imageShootPowerImlec->mTop,
					app->mShotInputs->imageShootPowerImlec->mWidth,
					app->mShotInputs->imageShootPowerImlec->mHeight);



				if (app->mShotInputs->mShotPowerPercent >= 96.0f)
				{					
					app->mShotInputs->imagePowerBack->mEnabled = false;
					app->mShotInputs->imagePowerBack->mDown = false;
					app->mShotInputs->imagePowerBack->mPressed = false;
					app->mShotInputs->imagePowerBack->mPid = -1;
					app->mShotInputs->imagePowerBack->mStateChanged = true;

					app->mShotInputs->buttonOk->mEnabled = true;

					app->mShotInputs->mShotPowerPercent = 100.0f;
					float w = engine::getInstance()->mRenderer->mWidth;
					float h = engine::getInstance()->mRenderer->mHeight;

					float ww2 = (0.16f * h) / w;

					app->mShotInputs->imagePowerFront->resize(0.02f  , 0.2f + ((100.0f - app->mShotInputs->mShotPowerPercent) / 100.0f) * 0.75f, ww2 , 0.75f  * (app->mShotInputs->mShotPowerPercent / 100.0f) );


					app->mCurrentTutorialStatus = footballCraftApp::TutorialStatusShootConfirm;
					app->mShotInputs->imageShootPowerImlec->mVisible = false;

					engine::getInstance()->mSoundManager->playSound(14);
					app->mShotInputs->panelTutorialBack->mVisible = true;	
					app->mShotInputs->labelTutorialInfo->mVisible = true;

					std::vector<std::string> linest;
					linest.push_back("Now it is time to confirm");
					linest.push_back("your shoot. Press kick");
					linest.push_back("button to complete tutorial.");

					float wtp = (0.2 * 2.4) / renderer::getInstance()->mRatio;
					men->refreshLabel(app->mShotInputs->labelTutorialInfo, middlescore, 0.06, linest);
				}
			}

			if (app->mCurrentTutorialStatus == footballCraftApp::TutorialStatusShootConfirm)
			{
				int itime = mTutorialTimer * 2;

				if (itime % 2 == 0)
				{
					app->mShotInputs->buttonOk->getTexture(0)->mTextureID = app->mShotInputs->buttonOk->mDisabledTextureID;

				}
				else
					app->mShotInputs->buttonOk->getTexture(0)->mTextureID = app->mShotInputs->buttonOk->mDownTextureID;

			}
			mPreTutorialTimer = mTutorialTimer;
		}
		else if (app->mGameStatus == footballCraftApp::ShotConfirmedStatus)
		{
			app->mShotInputs->buttonOk->getTexture(0)->mTextureID = app->mShotInputs->buttonOk->mDisabledTextureID;
			app->mShotInputs->panelTutorialBack->mVisible = false;	
			app->mShotInputs->labelTutorialInfo->mVisible = false;

			app->mShotInputs->buttonTurnLeft->mEnabled = true;
			app->mShotInputs->buttonTurnRight->mEnabled = true;
			app->mShotInputs->buttonOk->mEnabled = true;
			app->mShotInputs->imagePowerBack->mEnabled = true;
			app->mShotInputs->buttonAim->mEnabled = true;
		}
	}


}

