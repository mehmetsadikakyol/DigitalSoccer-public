
#include "shotInputs.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Util/stringUtil.h"
#include "footballCraftApp.h"
#include "localization.h"
#include <sstream>
#include "../msA/Graphics/shaderDB.h"

void shotOk(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (app->mGameMode == footballCraftApp::TutorialMode && app->mGameStatus == footballCraftApp::ShotDecideStatus)
		if (app->mCurrentTutorialStatus != footballCraftApp::TutorialStatusShootConfirm)
			return;

	app->mShotConfirmed = true;
}

void stopReplay(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (!app->mReplayStoppedByUser)
		app->mStopReplayWanted = true;
}

void pauseGame_click(float x, float y, float u, float v)
{
	/*engine::getInstance()->pause();
	shaderDB::setScreenFactor(1.0);
	return;*/
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	app->mShotInputs->panelBack->mVisible = true;
	app->mShotInputs->imagePauseHeaderLine->mVisible = true;

	app->mShotInputs->labelPaused->mVisible = true;
	app->mShotInputs->buttonResume->mVisible = true;
	app->mShotInputs->buttonQuit->mVisible = true;

	app->mShotInputs->mPausedSounds.clear();


	for (int i = 4; i < 10; i++)
	{

		if (engine::getInstance()->mSoundManager->isSoundPlaying(i))
		{
			engine::getInstance()->mSoundManager->pauseSound(i);
			app->mShotInputs->mPausedSounds.push_back(i);
		}

	}

	engine::getInstance()->pause();

	app->reqBanner = 1;
}

void resumeGame(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	app->mShotInputs->panelBack->mVisible = false;
	app->mShotInputs->imagePauseHeaderLine->mVisible = false;
	app->mShotInputs->labelPaused->mVisible = false;
	app->mShotInputs->buttonResume->mVisible = false;
	app->mShotInputs->buttonQuit->mVisible = false;

	for (int i = 0; i < app->mShotInputs->mPausedSounds.size(); i++)
	{
		if (!engine::getInstance()->mSoundManager->isSoundPlaying(app->mShotInputs->mPausedSounds[i]))
			engine::getInstance()->mSoundManager->playSound(app->mShotInputs->mPausedSounds[i]);

	}

	engine::getInstance()->resume();

	app->reqBanner = 2;
}

void quitGame(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	app->mShotInputs->panelBack->mVisible = false;
	app->mShotInputs->imagePauseHeaderLine->mVisible = false;
	app->mShotInputs->labelPaused->mVisible = false;
	app->mShotInputs->buttonResume->mVisible = false;
	app->mShotInputs->buttonQuit->mVisible = false;

	engine::getInstance()->resume();

	if (app->mGameMode == footballCraftApp::TutorialMode)
	{
		app->mShowAds = false;
		app->mProfile->mPlayedTutorial = 1;
		app->mProfile->saveProfile();

		app->mShotInputs->buttonTurnLeft->mEnabled = true;
		app->mShotInputs->buttonTurnRight->mEnabled = true;
		app->mShotInputs->buttonOk->mEnabled = true;
		app->mShotInputs->imagePowerBack->mEnabled = true;
		app->mShotInputs->buttonAim->mEnabled = true;
	}

	app->mPlayer->getPropertiesFromProfile();
	renderer::getInstance()->mSlowMotion = false;
	renderer::getInstance()->mSuperSlowMotion = false;
	if (app->mReplayManager->mGoodGoalReplayFinished && ( app->mGameStatus == footballCraftApp::ReplayStartedStatus || app->mGameStatus == footballCraftApp::ReplayStatus))
	{
		app->mMenuWanted = gui::BestGoalsMenu;
		app->mShowAds = false; // todo remove this for more money :)
	}

	app->mReplayManager->mGoodGoalReplayFinished = true;
	app->exitMatch();

	if (app->mGameMode == footballCraftApp::OnlineMode)
		app->reqDisconnect = 1;

	app->reqBanner = 2;
}



void turnright_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (app->mGameMode == footballCraftApp::TutorialMode && app->mGameStatus == footballCraftApp::ShotDecideStatus)
		return;

	float offset = engine::getInstance()->mRenderer->mDeltaTime * 8.0f;

	app->mSign->mSignYawAngle += offset;

	if (app->mSign->mSignYawAngle < -30.0f)
		app->mSign->mSignYawAngle = -30.0f;
	if (app->mSign->mSignYawAngle > 30.0f)
		app->mSign->mSignYawAngle = 30.0f;

	app->mPlayer->mCurrentTransform = app->calculatePlayerShootOffsetTransform(); 
}

void turnleft_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (app->mGameMode == footballCraftApp::TutorialMode && app->mGameStatus == footballCraftApp::ShotDecideStatus)
		if (app->mCurrentTutorialStatus != footballCraftApp::TutorialStatusTurn)
			return;

	float offset = engine::getInstance()->mRenderer->mDeltaTime * -8.0f;

	app->mSign->mSignYawAngle += offset;

	if (app->mSign->mSignYawAngle < -30.0f)
		app->mSign->mSignYawAngle = -30.0f;
	if (app->mSign->mSignYawAngle > 30.0f)
		app->mSign->mSignYawAngle = 30.0f;

	app->mPlayer->mCurrentTransform = app->calculatePlayerShootOffsetTransform(); 
}

void aim_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (app->mGameMode == footballCraftApp::TutorialMode && app->mGameStatus == footballCraftApp::ShotDecideStatus)
		if (app->mCurrentTutorialStatus != footballCraftApp::TutorialStatusBallPoint)
			return;

	app->mAim->mAimOffsetX -= x * (240.0f / (float) engine::getInstance()->mRenderer->mHeight) * 1.5f;
	app->mAim->mAimOffsetY -= y * (240.0f / (float) engine::getInstance()->mRenderer->mHeight) * 1.5f;

	if (app->mAim->mAimOffsetY < -90.0f)
		app->mAim->mAimOffsetY = -90.0f;
	if (app->mAim->mAimOffsetY > -0.0f)
		app->mAim->mAimOffsetY = -0.0f;

	float sinAimY = app->mAim->mAimOffsetY / 90.0f;
	float cosAimY = sqrt(1.0 - sinAimY * sinAimY);

	if (app->mAim->mAimOffsetX < -90.0f * cosAimY)
		app->mAim->mAimOffsetX = -90.0f * cosAimY;
	if (app->mAim->mAimOffsetX > 90.0f * cosAimY)
		app->mAim->mAimOffsetX = 90.0f * cosAimY;
}

void power_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (app->mGameMode == footballCraftApp::TutorialMode && app->mGameStatus == footballCraftApp::ShotDecideStatus)
		if (app->mCurrentTutorialStatus != footballCraftApp::TutorialStatusPower)
			return;

	if (app->mShotInputs->mPowerBarIgnoreTimer > 0.0f)
		return;


    if (v >= -0.2 && v <= 1.2)
    {
        
        float vectory = 1.0f - v;
        
        if (vectory < 0.0)
            vectory = 0.0;
        
        if (vectory > 1.0)
            vectory = 1.0;
        
        //float vectory = 1.0f - ((float)tm->mTouchPointY / (float)engine::getInstance()->mRenderer->mHeight);
        //vectory -= 0.1f;
        //vectory /= 0.8f;
        
        app->mShotInputs->mShotPowerPercent = vectory * 100.0f;
        if(app->mShotInputs->mShotPowerPercent < 15.0f)
            app->mShotInputs->mShotPowerPercent = 15.0f;
        if(app->mShotInputs->mShotPowerPercent > 100.0f)
            app->mShotInputs->mShotPowerPercent = 100.0f;
        
        float w = engine::getInstance()->mRenderer->mWidth;
        float h = engine::getInstance()->mRenderer->mHeight;
        
        float ww2 = (0.16f * h) / w;
        
        app->mShotInputs->imagePowerFront->resize(0.02f  , 0.2f + ((100.0f - app->mShotInputs->mShotPowerPercent) / 100.0f) * 0.75f, ww2 , 0.75f  * (app->mShotInputs->mShotPowerPercent / 100.0f) );
    }

}

// the power bar spans most of the screen height, so the instant the thumb lifts off it, a part
// of the palm often grazes/slides the screen within the same region - a real touch, not a ghost
// one, but one that shouldn't be read as a new drag. power_click() itself checks this timer, so
// both a new touch-down and any touch-move are ignored for a short window after release.
void power_touchUp(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mShotInputs->mPowerBarIgnoreTimer = 0.12f;
}

void rightfoot_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mShotInputs->buttonRightFoot->mTapped = true;
	app->mShotInputs->buttonLeftFoot->mTapped = false;

	app->mProfile->mLeftFoot = 0;
	app->mCurrentLeftFoot = app->mProfile->mLeftFoot;
	app->mPlayer->mCurrentTransform = app->calculatePlayerShootOffsetTransform();
	app->mProfile->saveProfile();
}

void leftfoot_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mShotInputs->buttonRightFoot->mTapped = false;
	app->mShotInputs->buttonLeftFoot->mTapped = true;

	app->mProfile->mLeftFoot = 1;
	app->mCurrentLeftFoot = app->mProfile->mLeftFoot;
	app->mPlayer->mCurrentTransform = app->calculatePlayerShootOffsetTransform();
	app->mProfile->saveProfile();
}


shotInputs::shotInputs()
{
	mLoaded = false;
	mShotPowerPercent = 50.0f;
	mPowerBarIgnoreTimer = 0.0f;

	mGoalKeeperUpgradedTimer = -1.0;
}

void shotInputs::update()
{
	if(!mLoaded)
		return;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (mPowerBarIgnoreTimer > 0.0f)
	{
		mPowerBarIgnoreTimer -= renderer::getInstance()->mDeltaTime;
		if (mPowerBarIgnoreTimer < 0.0f)
			mPowerBarIgnoreTimer = 0.0f;
	}

	if (app->mGameStatus == footballCraftApp::ShotConfirmedStatus||
		app->mGameStatus == footballCraftApp::ReplayStatus||
		app->mGameStatus == footballCraftApp::ShotStartedStatus)
	{
		imagePowerBack->mVisible = false;
        imagePowerLines->mVisible = false;
		imagePowerFront->mVisible = false;
	}
}

void connectionlostok_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mShotInputs->panelConnectionBack->mVisible = false;
	app->mShotInputs->buttonConnectionLost->mVisible = false;
	app->mShotInputs->labelConnectionLostInfo->mVisible = false;

	engine::getInstance()->resume();

	if (app->mGameModeManager->mGoalCount > app->mGameModeManager->mRivalGoalCount)
		app->mProfile->mOnlineMedals += 3;
	else if (app->mGameModeManager->mGoalCount == app->mGameModeManager->mRivalGoalCount)
		app->mProfile->mOnlineMedals += 1;

	app->mProfile->saveProfile();

	app->mShowMatchResult = true;
	app->mPlayer->getPropertiesFromProfile();
	renderer::getInstance()->mSlowMotion = false;
	renderer::getInstance()->mSuperSlowMotion = false;
	app->mReplayManager->mGoodGoalReplayFinished = true;
	app->mMatchScreen->updateOnlinePostGame();
	app->exitMatch();

	if (app->mGameMode == footballCraftApp::OnlineMode)
		app->reqDisconnect = 1;
}

void shotInputs::showLostConnectionScreen()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	panelConnectionBack->mVisible = true;
	buttonConnectionLost->mVisible = true;
	labelConnectionLostInfo->mVisible = true;

	engine::getInstance()->pause();
}

void shotInputs::updateTeamNames()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));


	if (app->mGameMode == footballCraftApp::OnlineMode)
	{
		initNetworkInfo serverInitInfo = app->mUserInitNetworkInfo;
		initNetworkInfo clientInitInfo = app->mRivalInitNetworkInfo;
		if (!app->mUserIsServer)
		{
			serverInitInfo = app->mRivalInitNetworkInfo;
			clientInitInfo = app->mUserInitNetworkInfo;
		}

		std::stringstream sflagpath;
		sflagpath << "assets/flagtextures/";
		sflagpath << serverInitInfo.mUserPlayerData.mCountry;
		sflagpath << ".bmp";

		texture* text = fileManager::loadTexture(sflagpath.str().c_str(), false);		
		imageCountry->setTexture(0, text);

		std::stringstream sflagpathRiv;
		sflagpathRiv << "assets/flagtextures/";
		sflagpathRiv << clientInitInfo.mUserPlayerData.mCountry;
		sflagpathRiv << ".bmp";

		text = fileManager::loadTexture(sflagpathRiv.str().c_str(), false);		
		imageRivalCountry->setTexture(0, text);

		labelTeam->mText = ToStdString(serverInitInfo.mTeamName);
		labelRivalTeam->mText = ToStdString(clientInitInfo.mTeamName);

		bool clienttaken = false;
        bool clientnametaken = false;

		for (int i = 0; i < app->mProfilePictures.size(); i++)
		{
			if (app->mRivalInitNetworkInfo.mPlayerNetworkId.compare(app->mProfilePictures[i].mOwnerid) == 0)
			{
                clientnametaken = true;

				labelOtherPlayerTurn->mText = formatPlayerTurn(app->mProfilePictures[i].mNickName);
                if (app->mProfilePictures[i].mAvatarTexture != NULL)
                {
                    imageOtherPlayer->setTexture(0 , app->mProfilePictures[i].mAvatarTexture);
                    clienttaken = true;
                }
				
			}
		}
        if (!clientnametaken)
        {
            text = fileManager::loadTexture("assets/gui/images/avatar.png", false);
            labelOtherPlayerTurn->mText = formatPlayerTurn(ToStdString(app->mRivalInitNetworkInfo.mUserPlayerData.mPlayerNickName));
        }
		if (!clienttaken)
		{
            text = fileManager::loadTexture("assets/gui/images/avatar.png", false);
			imageOtherPlayer->setTexture(0, text);
		}



	}
	else
	{
		std::stringstream sflagpath;
		sflagpath << "assets/flagtextures/";
		sflagpath << app->mCountry;
		sflagpath << ".bmp";

		texture* text = fileManager::loadTexture(sflagpath.str().c_str(), false);		
		imageCountry->setTexture(0, text);

		std::stringstream sflagpathRiv;
		sflagpathRiv << "assets/flagtextures/";
		sflagpathRiv << app->mRivalCountry;
		sflagpathRiv << ".bmp";

		text = fileManager::loadTexture(sflagpathRiv.str().c_str(), false);		
		imageRivalCountry->setTexture(0, text);

		labelTeam->mText = ToStdString(app->mTeamName);
		labelRivalTeam->mText = ToStdString(app->mRivalTeamName);


	}

	labelTeam->mLeft = 0.15f;

	float totalw = 0.0;
	float tw, th;
	men->mSmallFont->getTextSize(labelTeam->mText, &tw, &th);
	labelTeamScore->mLeft = labelTeam->mLeft + tw / men->mWidth + 0.01f;

	men->mSmallFont->getTextSize(labelTeamScore->mText, &tw, &th);
	labelTire->mLeft = labelTeamScore->mLeft + tw / men->mWidth + 0.01f;

	men->mSmallFont->getTextSize(labelTire->mText, &tw, &th);
	labelRivalTeamScore->mLeft = labelTire->mLeft + tw / men->mWidth + 0.01f;

	men->mSmallFont->getTextSize(labelRivalTeamScore->mText, &tw, &th);
	labelRivalTeam->mLeft = labelRivalTeamScore->mLeft + tw / men->mWidth + 0.01f;

	men->mSmallFont->getTextSize(labelRivalTeam->mText, &tw, &th);
	totalw = labelRivalTeam->mLeft + tw / men->mWidth;

	totalw -= labelTeam->mLeft;

	float middlescore = (app->mTimer->mImage->mLeft + app->mTimer->mImage->mWidth) + (buttonLeftFoot->mLeft - (app->mTimer->mImage->mLeft + app->mTimer->mImage->mWidth)) * 0.5f;


	float startleft = middlescore - totalw * 0.5f;

	float offset = startleft - labelTeam->mLeft;

	labelTeam->mLeft += offset;
	labelRivalTeam->mLeft += offset;
	labelTeamScore->mLeft += offset;
	labelRivalTeamScore->mLeft += offset;
	labelTire->mLeft += offset;

}

void shotInputs::chooseRightFoot()
{
	rightfoot_click(0,0,0,0);
}

void shotInputs::chooseLeftFoot()
{
	leftfoot_click(0,0,0,0);
}

void shotInputs::render()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	if (app->mGameStatus == footballCraftApp::ShotDecideStatus || app->mGameStatus == footballCraftApp::ShotWatchStatus)
	{

		if (app->mGameMode == footballCraftApp::TournamentMode || app->mGameMode == footballCraftApp::OnlineMode)
		{
			glEnable( GL_BLEND );
			panelScoreBack->render(NULL);

			imageCountry->render(NULL);

			imageRivalCountry->render(NULL);

			men->mSmallFont->render(labelTeam->mText, labelTeam->mLeft * men->mWidth, labelTeam->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);

			men->mSmallFont->render(labelRivalTeam->mText, labelRivalTeam->mLeft * men->mWidth, labelRivalTeam->mTop * men->mHeight,1.0f, 1.0f, 1.0f, 1.0f);


			bool reverse = false;
			if (app->mGameMode == footballCraftApp::OnlineMode && !app->mUserIsServer)
				reverse = true;

			std::stringstream ss1;
			ss1 << app->mGameModeManager->mGoalCount;

			std::stringstream ss2;
			ss2 << app->mGameModeManager->mRivalGoalCount;

			labelTeamScore->mText = ss1.str();
			labelRivalTeamScore->mText = ss2.str();

			if (reverse)
			{
				labelTeamScore->mText = ss2.str();
				labelRivalTeamScore->mText = ss1.str();
			}

			men->mSmallFont->render(labelTeamScore->mText, labelTeamScore->mLeft * men->mWidth, labelTeamScore->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);

			men->mSmallFont->render(labelRivalTeamScore->mText, labelRivalTeamScore->mLeft * men->mWidth, labelRivalTeamScore->mTop * men->mHeight,1.0f, 1.0f, 1.0f, 1.0f);

			men->mSmallFont->render(labelTire->mText, labelTire->mLeft * men->mWidth, labelTire->mTop * men->mHeight,1.0f, 1.0f, 1.0f, 1.0f);

			if (app->mGameMode == footballCraftApp::OnlineMode && !app->mUserPlayerTurn)
			{	
				men->mFont->render(labelOtherPlayerTurn->mText, labelOtherPlayerTurn->mLeft * men->mWidth, labelOtherPlayerTurn->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0);

				imageOtherPlayer->render(NULL);
			}
		}
		if (app->mGameMode == footballCraftApp::SurvivalMode)
		{
			glEnable( GL_BLEND );
			panelScoreBack->render(NULL);

			men->mFont->render(labelBallLeft->mText, labelBallLeft->mLeft * men->mWidth, labelBallLeft->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);

			men->mFont->render(labelSurvivalScore->mText, labelSurvivalScore->mLeft * men->mWidth, labelSurvivalScore->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);


			for (int i = 0; i < app->mRemainingShoots; i++)
			{
				imageBallLeft[i]->render(NULL);
			}

			if (mGoalKeeperUpgradedTimer > 0.0f)
			{
				float alpha = mGoalKeeperUpgradedTimer;
				if (alpha > 1.0)
				{
					alpha = 1.0f;
				}
				men->mBiggerFont->render(labelGoalKeeperUpgraded->mText, labelGoalKeeperUpgraded->mLeft * men->mWidth, labelGoalKeeperUpgraded->mTop * men->mHeight, 1.0f, 0.6f, 0.0f, alpha);

				mGoalKeeperUpgradedTimer -= renderer::getInstance()->mDeltaTime;
			}
		}
	}

}


void shotInputs::resreshSurvivalComps()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	std::stringstream ss;
	ss << L(STR_SCORE_PREFIX);
	ss << app->mSurvivalGoalCount;
	labelSurvivalScore->mText = ss.str();
}

void shotInputs::load()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	float w = engine::getInstance()->mRenderer->mWidth;
	float h = engine::getInstance()->mRenderer->mHeight;

	//float pixelW = 1.05f / w;
	//float pixelH = 1.05f / h;

	float ww = (0.267f * h) / w;
	float ww2 = (0.16f * h) / w;
	float ww3 = (0.2667f * h) / w;


	buttonTurnRight = men->createButton(0.24f, 1.0, 0.76, 0.53, 0.1f, "assets/gui/images/rights.png", "assets/gui/images/rightsdown.png", "assets/gui/images/rights.png", true);
	buttonTurnRight->setColor(vec4(1.2,1.12,1.28,0.8));
	buttonTurnRight->mTouchOn = turnright_click;

	buttonTurnLeft = men->createButton(0.24f, 1.0, 0.24, 0.53, 0.1f, "assets/gui/images/lefts.png", "assets/gui/images/leftsdown.png", "assets/gui/images/lefts.png", true);
	buttonTurnLeft->setColor(vec4(1.2,1.12,1.28,0.8));
	buttonTurnLeft->mTouchOn = turnleft_click;

	imageTempLeftGlow = men->createImage(0.24f, 1.0, 0.24, 0.53, 0.1f, "assets/gui/images/leftsglow.png");
	imageTempLeftGlow->mVisible = false;

	
	float bstw = (0.1 * 2.4) / renderer::getInstance()->mRatio;
	buttonSkipTutorial = men->createButton(0.1, 2.4, 0.04 + bstw * 0.5, 0.1, 0.05, "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png","assets/gui/images/gbutton.png", true);
	buttonSkipTutorial->setColor(vec4(1,1,1,1));
	buttonSkipTutorial->mText = L(STR_SKIP_TUTORIAL);
	buttonSkipTutorial->mVisible = false;	
	buttonSkipTutorial->mClick = quitGame;

	buttonPause= new button(0.98f - (ww / 2.0f), 0.026f, (ww / 2.0f) , 0.134f, -0.91f,"");
	buttonPause->setTextureName(0, "assets/gui/images/pause.png");
	buttonPause->setDownTextureName("assets/gui/images/pause.png");
	buttonPause->mClick = pauseGame_click;
	engine::getInstance()->mGuiManager->addComponent(buttonPause);

	buttonRightFoot = men->createTapButton(0.12f, 1.0, 0.85, 0.1, 0.1f, "assets/gui/images/rightfoot.png", "assets/gui/images/rightfootdown.png");
	buttonRightFoot->mLeft = buttonPause->mLeft - buttonRightFoot->mWidth * 1.25f;
	buttonRightFoot->resize(buttonRightFoot->mLeft, buttonRightFoot->mTop, buttonRightFoot->mWidth, buttonRightFoot->mHeight);
	buttonRightFoot->mTouchDown = rightfoot_click;
	buttonLeftFoot = men->createTapButton(0.12f, 1.0, 0.75, 0.1, 0.1f, "assets/gui/images/leftfoot.png", "assets/gui/images/leftfootdown.png");
	buttonLeftFoot->mLeft = buttonRightFoot->mLeft - buttonLeftFoot->mWidth * 1.25f;
	buttonLeftFoot->resize(buttonLeftFoot->mLeft, buttonLeftFoot->mTop, buttonLeftFoot->mWidth, buttonLeftFoot->mHeight);
	buttonLeftFoot->mTouchDown = leftfoot_click;		


	buttonAim = new button(0.2f, 0.64f, 0.60f, 0.36f, 0.08f, ""); 
	buttonAim->setTextureName(0, "assets/gui/images/transparent.png");
	buttonAim->setDownTextureName("assets/gui/images/redback.png");
	buttonAim->setDisabledTextureName("assets/gui/images/transparent.png");
	buttonAim->mTouchMove = aim_click;
	engine::getInstance()->mGuiManager->addComponent(buttonAim);


	imagePowerFront = new image(0.02f  , 0.2f , ww2 , 0.75f, 0.06f);
	imagePowerFront->setTextureName(0, "assets/gui/images/shotpowerfront.png"); 
	engine::getInstance()->mGuiManager->addComponent(imagePowerFront);

    imagePowerLines = new image(0.02f  , 0.2f , ww2 , 0.75f, 0.04f);
    imagePowerLines->setTextureName(0, "assets/gui/images/shotpowerback.png");
    engine::getInstance()->mGuiManager->addComponent(imagePowerLines);

 	imagePowerBack = new image(0.0f, 0.2f, ww2 + 0.06, 0.75f, 0.02f);
	imagePowerBack->setTextureName(0, "assets/gui/images/transparentspb.png");
    imagePowerBack->mTouchMove = power_click;
	imagePowerBack->mTouchDown = power_click;
	imagePowerBack->mTouchUp = power_touchUp;
	engine::getInstance()->mGuiManager->addComponent(imagePowerBack);



	replayImage = men->createImage(0.16, 1.0, 0.1 / renderer::getInstance()->mRatio, 0.1, 0.08, "assets/gui/images/replay.png");
	replayImage->mVisible = false;


	float hok = 0.25;
	float offsetok = 0.03;
	float wok = hok / renderer::getInstance()->mRatio;
	float offsetokw = offsetok / renderer::getInstance()->mRatio;

	buttonOk = men->createButton(hok, 1.0, 1.0 - offsetokw - wok * 0.5, 1.0 - offsetok - hok * 0.5, 0.01f,"assets/gui/images/ok.png", "assets/gui/images/okdown.png", "assets/gui/images/ok.png");
	buttonOk->mClick = shotOk;  




	buttonStopReplay = new button(0.98f - (ww / 2.0f), 0.826f, (ww / 2.0f) , 0.134f, -0.91f,"");
	buttonStopReplay->setTextureName(0, "assets/gui/images/stopreplay.png");
	buttonStopReplay->setDownTextureName("assets/gui/images/stopreplaydown.png");
	buttonStopReplay->mClick = stopReplay;  
	engine::getInstance()->mGuiManager->addComponent(buttonStopReplay);
	buttonStopReplay->mVisible = false;


	panelBack = men->createPanel(0.6, 1.0, 0.5, 0.5, 0.06);
	panelBack->mVisible = false;
	panelBack->mEnabledOnPause = true;


	float lineh = 1.0 / men->mHeight;	
	float lw = lineh / renderer::getInstance()->mRatio;

	imagePauseHeaderLine =  new image(panelBack->mLeft , panelBack->mTop + panelBack->mHeight * 0.28, panelBack->mWidth , lineh, 0.003);
	imagePauseHeaderLine->setTextureName(0, "assets/gui/images/line.png");
	imagePauseHeaderLine->mEnabledOnPause = true;
	imagePauseHeaderLine->mVisible = false;
	engine::getInstance()->mGuiManager->addComponent(imagePauseHeaderLine);


	panelConnectionBack = men->createPanel(0.3, 2.0, 0.5, 0.5, 0.06);
	panelConnectionBack->mVisible = false;
	panelConnectionBack->mEnabledOnPause = true;

	labelConnectionLostInfo = men->createLabel(men->mFont, 0.5, 0.43, L(STR_CONNECTION_LOST));
	labelConnectionLostInfo->mVisible = false;
	labelConnectionLostInfo->mEnabledOnPause = true;

	buttonConnectionLost = men->createButton(0.1, 2.0, 0.5, 0.56, 0.04, "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonConnectionLost->mText = L(STR_OK);
	buttonConnectionLost->mVerticalTextOffset = -0.001;
	buttonConnectionLost->mVisible = false;
	buttonConnectionLost->mEnabledOnPause = true;
	buttonConnectionLost->mClick = connectionlostok_click;



	labelPaused = men->createLabel(men->mBiggerFont, 0.5, 0.28, L(STR_PAUSED));
	labelPaused->mVisible = false;
	labelPaused->mEnabledOnPause = true;

	buttonResume = men->createButton(0.1, 2.25, 0.5, 0.51, 0.04, "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonResume->mText = L(STR_RESUME);
	buttonResume->mVerticalTextOffset = -0.001;
	buttonResume->mVisible = false;
	buttonResume->mEnabledOnPause = true;
	buttonResume->mClick = resumeGame;

	buttonQuit = men->createButton(0.1, 2.25, 0.5, 0.68, 0.04, "assets/gui/images/mbutton.png", "assets/gui/images/mbuttondown.png");
	buttonQuit->mText = L(STR_QUIT);
	buttonQuit->mVisible = false;
	buttonQuit->mEnabledOnPause = true;
	buttonQuit->mClick = quitGame;


	float middlescore = (app->mTimer->mImage->mLeft + app->mTimer->mImage->mWidth) + (buttonLeftFoot->mLeft - (app->mTimer->mImage->mLeft + app->mTimer->mImage->mWidth)) * 0.5f;

	float prat = (0.5 * renderer::getInstance()->mRatio) / 0.08;
	panelScoreBack = men->createPanel(0.08, prat, middlescore, 0.084, 0.06, false);
	panelScoreBack->mFillImage->mColor[3] = 0.25f;
	panelScoreBack->mVisible = false;

	float wb = 0.04 / renderer::getInstance()->mRatio;

	imageShootPowerImlec = men->createImage(0.1, 1.0f, 0.02f + ww2 , 0.575f, 0.01, "assets/gui/images/leftbar.png");
	imageShootPowerImlec->mVisible = false;

	imageOtherPlayer = men->createImage(0.08, 1.0f, 0.5, 0.2f, 0.04, "assets/gui/images/avatar.png");
	imageOtherPlayer->mLeft = panelScoreBack->mLeft;
	imageOtherPlayer->mTop = panelScoreBack->mTop + panelScoreBack->mHeight + 0.02f;
	imageOtherPlayer->resize(imageOtherPlayer->mLeft,imageOtherPlayer->mTop,imageOtherPlayer->mWidth,imageOtherPlayer->mHeight);
	imageOtherPlayer->mVisible = false;

	labelOtherPlayerTurn = men->createLabel(men->mFont, 0.5f, 0.2f, L(STR_OTHER_PLAYERS_TURN));
	labelOtherPlayerTurn->mLeft = imageOtherPlayer->mLeft + imageOtherPlayer->mWidth + 0.005;
	labelOtherPlayerTurn->mTop = panelScoreBack->mTop + panelScoreBack->mHeight + 0.02f;
	labelOtherPlayerTurn->mVisible = false;


	float middlescore2 = (app->mShotInputs->buttonSkipTutorial->mLeft + app->mShotInputs->buttonSkipTutorial->mWidth) + (buttonLeftFoot->mLeft - (app->mShotInputs->buttonSkipTutorial->mLeft + app->mShotInputs->buttonSkipTutorial->mWidth)) * 0.5f;

	
	panelTutorialBack = men->createPanel(0.14, 3.43, middlescore2, 0.1, 0.06);
	panelTutorialBack->mVisible = false;

	std::vector<std::string> linest = L_lines(STR_TUTORIAL_WELCOME);
	labelTutorialInfo= men->createLabel(men->mFont, middlescore2, 0.06f, linest);
	labelTutorialInfo->mVisible = false;

	labelGoalKeeperUpgraded = men->createLabel(men->mBiggerFont, 0.5f, 0.2f, L(STR_GOALKEEPER_UPGRADED));
	labelGoalKeeperUpgraded->mVisible = false;

	labelBallLeft = men->createLabel(men->mFont, 0.5f, 0.084f, L(STR_BALL_LEFT_PREFIX));
	labelBallLeft->mLeft =  panelScoreBack->mLeft + wb * 0.5;
	labelBallLeft->mVisible = false;

	float wsb, wsh;
	men->mFont->getTextSize(labelBallLeft->mText, &wsb, &wsh);

	for (int i = 0; i < MAX_SURVIVAL_BALL; i++)
	{
		imageBallLeft[i]= men->createImage(0.04, 1.0f, panelScoreBack->mLeft + wb * (1.0f + (float)i)+ wsb / men->mWidth + wb * (0.175 + (float)i * 0.35), 0.084f , 0.04, "assets/gui/images/ball.png");
		imageBallLeft[i]->mVisible = false;
	}

	labelSurvivalScore = men->createLabel(men->mFont, 0.5f, 0.084f, "Score : 999");
	men->mFont->getTextSize(labelSurvivalScore->mText, &wsb, &wsh);
	labelSurvivalScore->mLeft =  panelScoreBack->mLeft + panelScoreBack->mWidth - wsb / men->mWidth - wb * 0.5;
	labelSurvivalScore->mVisible = false;


	labelTeam = men->createLabel(men->mSmallFont, 0.5f, 0.084f, "Team 1");
	labelTeam->mLeft = 0.15f;
	labelTeam->mVisible = false;

	labelRivalTeam = men->createLabel(men->mSmallFont, 0.5f, 0.084f, "Team 2");
	labelRivalTeam->mLeft = 0.15f;
	labelRivalTeam->mVisible = false;


	labelTeamScore = men->createLabel(men->mSmallFont, 0.5f, 0.084f, "0");
	labelTeamScore->mLeft = 0.35f;
	labelTeamScore->mVisible = false;

	labelRivalTeamScore = men->createLabel(men->mSmallFont, 0.5f, 0.084f, "0");
	labelRivalTeamScore->mLeft = 0.35f;
	labelRivalTeamScore->mVisible = false;

	labelTire = men->createLabel(men->mSmallFont, 0.5f, 0.084f, "-");
	labelTire->mVisible = false;

	float wf = 0.04 / renderer::getInstance()->mRatio;
	imageCountry = men->createImage(0.04, 1.5f, panelScoreBack->mLeft + wf * 0.5f + 0.02f, 0.084f, 0.04, "assets/flagtextures/US.bmp");
	imageCountry->mVisible = false;

	imageRivalCountry = men->createImage(0.04, 1.5f, panelScoreBack->mLeft + panelScoreBack->mWidth - wf * 0.5f - 0.02f, 0.084f, 0.04, "assets/flagtextures/UK.bmp");
	imageRivalCountry->mVisible = false;



	mLoaded = true;

}
