
#include "replayManager.h"
#include "footballCraftApp.h"
#include "../msA/Graphics/shaderDB.h"



replayManager::replayManager()
{
	mReplayShowCount = 0;
	mGoodGoalReplayFinished = true;
	mReplayLoaded = false;
	mCamLinePassed = false;
}

void replayManager::update()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	if (app->mGameStatus == footballCraftApp::ShotStartedStatus )
	{
		float index = app->mShotLifeTime * 100.0f;

		if(index >= app->mShotCalculator->mReplayData->mBallWayList.size() - 1 && app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1000
				&& app->mGameMode != footballCraftApp::HitTargetsMode && app->mGameMode != footballCraftApp::OnlineMode)
		{
			mGoodGoalReplayFinished = false;
			mReplayShowCount = 0;
			app->startReplay();
			engine::getInstance()->mSoundManager->playSound(6);
		}
	}


	

	engine::getInstance()->mRenderer->mSuperSlowMotion = false;
	if (app->mGameStatus == footballCraftApp::ReplayStartedStatus)
	{
		float index = app->mShotLifeTime * 100.0f;

		if (mReplayShowCount == 1)
		{
			if (index > 0 && index < app->mShotCalculator->mReplayData->mTargetIndex)
			{
				engine::getInstance()->mRenderer->mSuperSlowMotion = true;
				float timeLen = (float)app->mShotCalculator->mReplayData->mTargetIndex / 100.0f;
				vec3 bPos;
				bPos.x = app->mShotCalculator->mReplayData->mBallWayList[0].m[12];
				bPos.y = app->mShotCalculator->mReplayData->mBallWayList[0].m[13];
				bPos.z = app->mShotCalculator->mReplayData->mBallWayList[0].m[14];



				float angle = atan2(bPos.x, (app->mSoccerField->mSoccerFieldLenght / 2.0f) - bPos.z);

				vec3 dist = bPos - app->mBall->mCurrentBallPos;
				dist.y = 0.0;
				float distLen = dist.length() * 0.5 ;

				vec3 from, to, up;
				from.x =  bPos.x + sin(angle) * 8.0f - sin(angle) * distLen;
				from.y =  2.1f + app->mShotLifeTime * (0.5 / timeLen);
				from.z =  bPos.z - cos(angle) * 8.0f + cos(angle) * distLen;

				to.x =  bPos.x - sin(angle) * distLen;
				to.y =  1.4f + app->mShotLifeTime * (0.25 / timeLen);
				to.z =  bPos.z + cos(angle) * distLen;

				engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z, 						
					to.x, to.y, to.z,
					0,1,0);

			}
		}


		if (mReplayShowCount == 3)
		{
			if (index > 0 && index < app->mShotCalculator->mReplayData->mTargetIndex)
			{
				engine::getInstance()->mRenderer->mSuperSlowMotion = true;
				if (app->mShotCalculator->mReplayData->mBallWayList[index].m[14] < app->mSoccerField->mSoccerFieldLenght / 2.0f && !mCamLinePassed)
				{

				mCamBallPosX = app->mBall->mBallModel->getTransform().m[12];
				mCamBallPosY = app->mBall->mBallModel->getTransform().m[13];
				mCamBallPosZ = app->mBall->mBallModel->getTransform().m[14];

				if (mCamBallPosY < 1.5f)
				mCamBallPosY = 1.5f;
				if (mCamBallPosY > 4.5f)
				mCamBallPosY = 4.5f;
				}
				else
				{
				mCamLinePassed = true;
				}

				vec3 from, to, up;
				from.x =  app->mShotCalculator->mReplayData->mBallWayList[0].m[12];
				from.y =  4.0;
				from.z =  app->mShotCalculator->mReplayData->mBallWayList[0].m[14]- 10.0;


				vec3 totaldif;
				totaldif.x = app->mShotCalculator->mReplayData->mBallWayList[0].m[12];
				totaldif.y = 0;
				totaldif.z = app->mSoccerField->mSoccerFieldLenght / 2.0f - app->mShotCalculator->mReplayData->mBallWayList[0].m[14];

				float totaldiflen = totaldif.length();

				float maxgo = totaldiflen * 0.3;

				vec3 dif;
				dif.x = app->mShotCalculator->mReplayData->mBallWayList[0].m[12] - mCamBallPosX;
				dif.y = 0;
				dif.z = app->mShotCalculator->mReplayData->mBallWayList[0].m[14] - mCamBallPosZ;

				float diflen = (dif.length() / totaldiflen) * maxgo;

				float angle = atan2(app->mShotCalculator->mReplayData->mBallWayList[0].m[12], (app->mSoccerField->mSoccerFieldLenght / 2.0f) - app->mShotCalculator->mReplayData->mBallWayList[0].m[14]);

				if (diflen > maxgo) {
				diflen = maxgo;
				}


				if (index > 0 )
				{
				from.x =  app->mShotCalculator->mReplayData->mBallWayList[0].m[12] - diflen * sin(angle);
				from.y =  4.0;
				from.z =  app->mShotCalculator->mReplayData->mBallWayList[0].m[14]- 10.0 + diflen * cos(angle);
				}

				to.x =  0;
				to.y =  1.5;
				to.z =  app->mSoccerField->mSoccerFieldLenght / 2.0f;

				engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z, 				
				to.x, to.y, to.z,
				0,1,0);


			}

			// burasi sadece share snapshot icin
			if (app->mSnapShotReplay == 1)
			{
				app->mShotInputs->buttonPause->mVisible = false;
				app->mShotInputs->buttonStopReplay->mVisible = false;
				app->mSnapShotReplay = 2;
				engine::getInstance()->mRenderer->mScene->getCamera()->changeProjectionMatrix(22.0f, engine::getInstance()->mRenderer->mRatio, 1.0f, 250.0f);

				engine::getInstance()->pause();
				shaderDB::setScreenFactor(1.0);

				app->reqShare = 1;


				mCamBallPosX = app->mBall->mBallModel->getTransform().m[12];
				mCamBallPosY = app->mBall->mBallModel->getTransform().m[13];
				mCamBallPosZ = app->mBall->mBallModel->getTransform().m[14];

				if (mCamBallPosY < 1.5f)
				mCamBallPosY = 1.5f;
				if (mCamBallPosY > 4.5f)
				mCamBallPosY = 4.5f;


				vec3 from, to, up;
				from.x =  app->mShotCalculator->mReplayData->mBallWayList[0].m[12];
				from.y =  2.5;
				from.z =  app->mShotCalculator->mReplayData->mBallWayList[0].m[14]- 8.0;



				to.x =  0;
				to.y =  0.0;
				to.z =  app->mSoccerField->mSoccerFieldLenght / 2.0f;

				engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,
				to.x, to.y, to.z,
				0,1,0);
				
			}
		}

		if (mReplayShowCount == 2)
		{
			

			if (index > 0 && index < app->mShotCalculator->mReplayData->mTargetIndex)
			{
				
				engine::getInstance()->mRenderer->mSuperSlowMotion = true;

				vec3 campos(app->mShotCalculator->mReplayData->mTargetPos.x * 0.5, 4.5, 70.0f);
				vec3 ballstartpos = vec3(app->mShotCalculator->mReplayData->mTargetPos.x * 0.5,app->mShotCalculator->mReplayData->mBallWayList[0].m[13],app->mShotCalculator->mReplayData->mBallWayList[0].m[14]);

				vec3 from, to, up;
				from.x = campos.x;  
				from.y = campos.y;
				from.z = campos.z;

				to.x =  ballstartpos.x;  
				to.y =  ballstartpos.y;
				to.z =  ballstartpos.z;

				engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,				
					to.x, to.y, to.z,
					0,1,0);

				
				/*vec3 ballstartpos = vec3(app->mShotCalculator->mReplayData->mBallWayList[0].m[12],app->mShotCalculator->mReplayData->mBallWayList[0].m[13],app->mShotCalculator->mReplayData->mBallWayList[0].m[14]);
				vec3 diffpos = app->mShotCalculator->mReplayData->mTargetPos - ballstartpos;

				vec3 middlepos(ballstartpos.x + diffpos.x * 0.75, 0.0, ballstartpos.z + diffpos.z * 0.75);
				vec3 campos(middlepos.x + 15, 0.0, middlepos.z);


				if (app->mShotCalculator->mReplayData->mBallWayList[index].m[14] < app->mSoccerField->mSoccerFieldLenght / 2.0f && !mCamLinePassed)
				{
					mCamBallPosX = app->mBall->mBallModel->getTransform().m[12];
					mCamBallPosZ = app->mBall->mBallModel->getTransform().m[14];
				}
				else
				{
					mCamLinePassed = true;
				}

				vec3 from, to, up;
				from.x = campos.x;  
				from.y = 1.75;
				from.z = campos.z;

				to.x =  mCamBallPosX;  
				to.y =  1.75;
				to.z =  mCamBallPosZ;



				engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,				
					to.x, to.y, to.z,
					0,1,0);*/
			}


		}

		if(index >= app->mShotCalculator->mReplayData->mBallWayList.size() - 1)
		{
			if (mReplayLoaded)
			{
				if (mReplayShowCount < 3)
				{
					app->startReplay();

					mCamLinePassed = false;

					if (mReplayShowCount == 3)
					{

						mCamBallPosX = app->mShotCalculator->mReplayData->mBallWayList[0].m[12];
						mCamBallPosY = app->mShotCalculator->mReplayData->mBallWayList[0].m[13];
						mCamBallPosZ = app->mShotCalculator->mReplayData->mBallWayList[0].m[14];

						if (mCamBallPosY < 1.5f)
						mCamBallPosY = 1.5f;
						if (mCamBallPosY > 4.5f)
						mCamBallPosY = 4.5f;


						vec3 from, to, up;

						from.x =  app->mShotCalculator->mReplayData->mBallWayList[0].m[12];
						from.y =  4.0;
						from.z =  app->mShotCalculator->mReplayData->mBallWayList[0].m[14] - 10.0;

						to.x =  0;
						to.y =  1.5;
						to.z =  app->mSoccerField->mSoccerFieldLenght / 2.0f;



						engine::getInstance()->mRenderer->mScene->getCamera()->changeProjectionMatrix(40.0f, engine::getInstance()->mRenderer->mRatio, 1.0f, 250.0f);

						engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,							
						to.x, to.y, to.z,
						0,1,0);

			
					}

					if (mReplayShowCount == 2)
					{
						vec3 campos(app->mShotCalculator->mReplayData->mTargetPos.x * 0.5, 4.5, 70.0f);
						vec3 ballstartpos = vec3(app->mShotCalculator->mReplayData->mTargetPos.x * 0.5,app->mShotCalculator->mReplayData->mBallWayList[0].m[13],app->mShotCalculator->mReplayData->mBallWayList[0].m[14]);

						vec3 from, to, up;
						from.x = campos.x;  
						from.y = campos.y;
						from.z = campos.z;

						to.x =  ballstartpos.x;  
						to.y =  ballstartpos.y;
						to.z =  ballstartpos.z;

						engine::getInstance()->mRenderer->mScene->getCamera()->changeProjectionMatrix(20.0f, engine::getInstance()->mRenderer->mRatio, 1.0f, 250.0f);


						engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,				
							to.x, to.y, to.z,
							0,1,0);

						/*vec3 ballstartpos = vec3(app->mShotCalculator->mReplayData->mBallWayList[0].m[12],app->mShotCalculator->mReplayData->mBallWayList[0].m[13],app->mShotCalculator->mReplayData->mBallWayList[0].m[14]);
						vec3 diffpos = app->mShotCalculator->mReplayData->mTargetPos - ballstartpos;

						vec3 middlepos(ballstartpos.x + diffpos.x * 0.75, 0.0, ballstartpos.z + diffpos.z * 0.75);
						vec3 campos(middlepos.x + 15, 0.0, middlepos.z);

						mCamBallPosX = app->mShotCalculator->mReplayData->mBallWayList[0].m[12] ;
						mCamBallPosZ = app->mShotCalculator->mReplayData->mBallWayList[0].m[14] ;


						vec3 from, to, up;
						from.x = campos.x;  
						from.y = 1.75;
						from.z = campos.z;

						to.x =  mCamBallPosX;  
						to.y =  1.75;
						to.z =  mCamBallPosZ;

						engine::getInstance()->mRenderer->mScene->getCamera()->changeProjectionMatrix(40.0f, engine::getInstance()->mRenderer->mRatio, 1.0f, 250.0f);


						engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,				
							to.x, to.y, to.z,
							0,1,0);*/
					}
				}
				else
				{
					renderer::getInstance()->mSlowMotion = false;
					renderer::getInstance()->mSuperSlowMotion = false;
					app->mPlayer->getPropertiesFromProfile();
					app->mMenuWanted = gui::BestGoalsMenu;
					app->mShowAds = false; // todo remove this for more money :)
					app->exitMatch();
				}		
			}
			else // good goal replay
			{
				mGoodGoalReplayFinished = true;
			}
		}
	}
}
