
#include "playMenu.h"
#include "../maps.h"
#include "../footballCraftApp.h"
#include "../localization.h"
#include "../../msA/Util/profileRepository.h"
#include "../../msA/Util/flags.h"
#include "../../msA/Util/stringUtil.h"
#include <sstream>

void tournament_tapped(float x, float y, float u, float v, bool playSound);

void tour_tapped(float x, float y, float u, float v)
{
	tournament_tapped(x,y,u,v,true);
}

void refreshdifficultycomps()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	std::stringstream sd;


	if (men->buttonCustomDistance->mTapped )
	{
		sd << L(STR_DISTANCE_PREFIX);


		if (app->mGameDistanceDifficulty == 0)
			sd << "20m - 30m";
		else if (app->mGameDistanceDifficulty == 1)
			sd << "30m - 40m";
		else if (app->mGameDistanceDifficulty == 2)
			sd << "40m - 50m";
		else
			sd << L(STR_UNKNOWN);
	}
	else
	{
		sd << L(STR_DIFFICULTY_PREFIX);
		if (app->mGameDifficulty == 0)
			sd << L(STR_EASY);
		else if (app->mGameDifficulty == 1)
			sd << L(STR_MEDIUM);
		else if (app->mGameDifficulty == 2)
			sd << L(STR_HARD);
		else
			sd << L(STR_UNKNOWN);
	}


	men->labelSdifficulty->mText = sd.str();
	float tw, th;
	men->mFont->getTextSize(sd.str(), &tw, &th);
	men->labelSdifficulty->mLeft = 0.5 - (tw * 0.5) / men->mWidth;

	men->buttonDifficultyNext->mEnabled = true;
	men->buttonDifficultyPre->mEnabled = true;

	if (men->buttonCustomDistance->mTapped )
	{
		if (app->mGameDistanceDifficulty == 0)
		{
			men->buttonDifficultyPre->mEnabled = false;
		}
		if (app->mGameDistanceDifficulty == 2)
		{
			men->buttonDifficultyNext->mEnabled = false;
		}
	}
	else
	{
		int maxdif = app->mProfile->mUnlockedStageNumber / ((MAX_MAPS * 3) - 2);
		if (maxdif > 2)
			maxdif = 2;

		if (app->mGameDifficulty == 0)
		{
			men->buttonDifficultyPre->mEnabled = false;
		}
		if (app->mGameDifficulty == maxdif)
		{
			men->buttonDifficultyNext->mEnabled = false;
		}
	}

}

void untabplaymenusubcomponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	men->panelBack->mVisible = false;
	men->imageStageCountry->mVisible = false;
	men->imageCountry->mVisible = false;
	men->labelTdifficulty->mVisible = false;
	men->labelTstagenum->mVisible = false;
	men->labelTstagename->mVisible = false;
	men->labelTcountryname->mVisible = false;
	men->labelAllStages->mVisible = false;
	men->buttonTournamentNext->mVisible = false;
	men->buttonTournamentPre->mVisible = false;

	men->panelSBack->mVisible = false;
	men->labelSdifficulty->mVisible = false;
	men->buttonDifficultyNext->mVisible = false;
	men->buttonDifficultyPre->mVisible = false;

	men->labelSurvivalRecord->mVisible = false;

	men->labelOnlineScore->mVisible = false;
	men->buttonAutoMatch->mVisible = false;
	men->buttonInvite->mVisible = false;
	men->imageOnlineScore->mVisible = false;

	men->labelGameError->mVisible = false;
	men->buttonGameError->mVisible = false;

	if (men->mOnlineInvites <= 0)
		men->imageInvites->mVisible = false;


	for (int i = 0; i < 3; i++)
	{
		men->imageStageIndex[i]->mVisible = false;
		men->labelStageIndex[i]->mVisible = false;
	}

}

void untabplaymenudowncomponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	men->buttonTournament->mVisible = false;
	men->buttonMultiPlayer->mVisible = false;
	men->buttonSurvival->mVisible = false;

	men->buttonWallKick->mVisible = false;
	men->buttonRandomShoots->mVisible = false;
	men->buttonHitTargets->mVisible = false;
	men->buttonCustomDistance->mVisible = false;
	


}

void playmenuback_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mProfile->saveProfile();

	app->mGui->setMenu(gui::MainMenu);

	askForRate();

}

void errorok_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
	engine::getInstance()->mSoundManager->playSound(0);
	men->mShowGameError = false;

	tournament_tapped(0,0,0,0, false);
}

void automatch_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	// Auto Match no longer needs Google Play Games sign-in - it uses its own relay (with a
	// CPU-opponent fallback) now, not Play Games' real-time multiplayer.
	app->prepareNewOnline();

	app->reqAutoMatch = 1;
	app->mParticipantMode = footballCraftApp::ParticipantModeAuto;

	app->mAutoMatchTimer = 60.0f;

	engine::getInstance()->mSoundManager->playSound(0);

	app->disableMenu();
	LOGE("button returned");

}

void handleInvites_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
	app->prepareNewOnline();
	app->reqHandleInvites = 1;
	engine::getInstance()->mSoundManager->playSound(0);

	app->mParticipantMode = footballCraftApp::ParticipantModeInvite;
	men->imageInvites->mVisible = false;
	men->mOnlineInvites = 0;

	app->disableMenu();

	app->mGameStatus = footballCraftApp::WaitingNetworkStatus;
}

void invite_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

#ifndef IS_PC
	if (app->mSignedIn == 0)
	{
        #ifdef IS_IOS
            askForConnect();
       #endif
		app->reqSignOperation = 1;
		return;
	}
#endif

	app->prepareNewOnline();

	app->reqInvite = 1;
	app->mParticipantMode = footballCraftApp::ParticipantModeInvite;


	engine::getInstance()->mSoundManager->playSound(0);

	app->disableMenu();
}


void nexttournament_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mLastPlayedStageNumber ++;
	app->mProfile->saveProfile();

	
	tournament_tapped(0,0,0,0,false);
}


void pretournament_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mLastPlayedStageNumber --;
	app->mProfile->saveProfile();

	
	tournament_tapped(0,0,0,0,false);
}

void prediff_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
	engine::getInstance()->mSoundManager->playSound(0);

	if (men->buttonCustomDistance->mTapped )
	{
		if (app->mGameDistanceDifficulty > 0)
			app->mGameDistanceDifficulty --;
	}
	else
	{
		if (app->mGameDifficulty > 0)
			app->mGameDifficulty --;
	}


	refreshdifficultycomps();
}

void nextdiff_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
	engine::getInstance()->mSoundManager->playSound(0);

	if (men->buttonCustomDistance->mTapped )
	{
		if (app->mGameDistanceDifficulty < 2)
			app->mGameDistanceDifficulty ++;
	}
	else
	{
		if (app->mGameDifficulty < 2)
			app->mGameDifficulty ++;
	}


	refreshdifficultycomps();
}


void wallkick_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();

    men->buttonTournament->mTapped = false;
    men->buttonMultiPlayer->mTapped = false;
    men->buttonSurvival->mTapped = false;
    men->buttonWallKick->mTapped = true;
    men->buttonCustomDistance->mTapped = false;


	men->panelSBack->mVisible = true;
	men->labelSdifficulty->mVisible = true;
	men->buttonDifficultyNext->mVisible = true;
	men->buttonDifficultyPre->mVisible = true;

	refreshdifficultycomps();


}
void wall_tapped(float x, float y, float u, float v)
{
	wallkick_tapped(x,y,u,v,true);
}


void randomshoots_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();

	men->buttonRandomShoots->mTapped = true;
	men->buttonHitTargets->mTapped = false;


	men->panelSBack->mVisible = true;
	men->labelSdifficulty->mVisible = true;
	men->buttonDifficultyNext->mVisible = true;
	men->buttonDifficultyPre->mVisible = true;

	refreshdifficultycomps();


}


void hittargets_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
    if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();

	men->buttonRandomShoots->mTapped = false;
	men->buttonHitTargets->mTapped = true;

	men->panelSBack->mVisible = true;
	men->labelSdifficulty->mVisible = true;
	men->buttonDifficultyNext->mVisible = true;
	men->buttonDifficultyPre->mVisible = true;

	refreshdifficultycomps();


}

void hittargets_tapped(float x, float y, float u, float v)
{
	hittargets_tapped(x,y,u,v,true);
}

void customdistance_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();

    men->buttonTournament->mTapped = false;
    men->buttonMultiPlayer->mTapped = false;
    men->buttonSurvival->mTapped = false;
    men->buttonWallKick->mTapped = false;
    men->buttonCustomDistance->mTapped = true;

	men->panelSBack->mVisible = true;
	men->labelSdifficulty->mVisible = true;
	men->buttonDifficultyNext->mVisible = true;
	men->buttonDifficultyPre->mVisible = true;

	refreshdifficultycomps();


}

void tournament_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->refreshNewStage();

	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();

	men->buttonTournament->mTapped = true;
	men->buttonMultiPlayer->mTapped = false;
	men->buttonSurvival->mTapped = false;
	men->buttonWallKick->mTapped = false;
   	men->buttonCustomDistance->mTapped = false;

	/////////////////////////////////////////////////////////
	if (men->mShowGameError)
	{
		men->panelSBack->mVisible = true;
		men->labelGameError->mVisible = true;
		men->buttonGameError->mVisible = true;

		men->mShowGameError = false;
	}
	else
	{

		std::string currentCountry = app->mCurrentStage.mCountry;

		std::stringstream smappath;
		smappath << "assets/maps/";
		smappath << currentCountry;
		smappath << ".png";

		texture* text = fileManager::loadTexture(smappath.str().c_str(), false);	
		men->imageStageCountry->setTexture(0, text);

		std::stringstream sflagpath;
		sflagpath << "assets/flagtextures/";
		sflagpath << currentCountry;
		sflagpath << ".bmp";

		text = fileManager::loadTexture(sflagpath.str().c_str(), false);		
		men->imageCountry->setTexture(0, text);

		float sml = men->imageStageCountry->mLeft;
		float smt = men->imageStageCountry->mTop;
		float smw = men->imageStageCountry->mWidth;
		float smh = men->imageStageCountry->mHeight;

		int mapindex = maps::getMapIndex(currentCountry);

		std::stringstream sd;
		sd << L(STR_DIFFICULTY_PREFIX);
		if (app->mCurrentStage.mDifficulty == 0)
			sd << L(STR_EASY);
		else if (app->mCurrentStage.mDifficulty == 1)
			sd << L(STR_MEDIUM);
		else if (app->mCurrentStage.mDifficulty == 2)
			sd << L(STR_HARD);
		else
			sd << L(STR_UNKNOWN);

		men->labelTdifficulty->mText = sd.str();
		float tw, th;
		men->mFont->getTextSize(sd.str(), &tw, &th);
		men->labelTdifficulty->mLeft = 0.5 - (tw * 0.5) / men->mWidth;

		std::stringstream ssn;
		ssn << L(STR_STAGE_PREFIX);
		ssn << (app->mProfile->mLastPlayedStageNumber + 1);
		men->labelTstagenum->mText = ssn.str();

		std::string s = ToStdString(app->mCurrentStage.mTeamName);
		men->labelTstagename->mText = s;

		men->labelTcountryname->mText = maps::getCountryName(mapindex);

		int maxmaps = 3;
		if (currentCountry.compare("DD") == 0)
			maxmaps = 1;
		for (int i = 0; i < maxmaps; i++)
		{
			vec2 uv = maps::getStageIndexCoords(mapindex, i);
			std::string city = maps::getStageIndexName(mapindex, i);



			men->imageStageIndex[i]->mLeft = sml + uv.x * smw - men->imageStageIndex[i]->mWidth * 0.5f;
			men->imageStageIndex[i]->mTop = smt + uv.y * smh - men->imageStageIndex[i]->mHeight * 0.5f;
			men->imageStageIndex[i]->resize(men->imageStageIndex[i]->mLeft, men->imageStageIndex[i]->mTop, men->imageStageIndex[i]->mWidth, men->imageStageIndex[i]->mHeight);

			men->labelStageIndex[i]->mTop = men->imageStageIndex[i]->mTop;
			men->labelStageIndex[i]->mLeft = men->imageStageIndex[i]->mLeft + men->imageStageIndex[i]->mWidth * 1.1f; 
			men->labelStageIndex[i]->mText = city;

		}
		/////////////////////////////////////////////////////////
		men->panelBack->mVisible = true;
		men->imageStageCountry->mVisible = true;
		men->imageCountry->mVisible = true;
		men->labelTdifficulty->mVisible = true;
		men->labelTstagenum->mVisible = true;
		men->labelTstagename->mVisible = true;
		men->labelTcountryname->mVisible = true;


		int stagein = app->mProfile->mLastPlayedStageNumber % ((MAX_MAPS * 3) - 2);
		int innerindex = stagein % 3;
		for (int i = 0; i < maxmaps; i++)
		{
			men->imageStageIndex[i]->mVisible = true;
			men->labelStageIndex[i]->mVisible = true;

			if (i == innerindex)
				men->imageStageIndex[i]->setColor(vec4(1,0,0,1));
			else if (i > innerindex)
				men->imageStageIndex[i]->setColor(vec4(1,1,1,1));
			else if (i < innerindex)
				men->imageStageIndex[i]->setColor(vec4(0,1,0,1));

		}


		if (app->mProfile->mUnlockedStageNumber >= MAX_STAGES + 1)
		{
			men->labelAllStages->mVisible = true;
			men->buttonTournamentNext->mVisible = true;
			men->buttonTournamentPre->mVisible = true;

			men->buttonTournamentNext->mEnabled = true;
			men->buttonTournamentPre->mEnabled = true;

			if (app->mProfile->mLastPlayedStageNumber == MAX_STAGES)
			{
				men->buttonTournamentNext->mEnabled = false;
			}
			if (app->mProfile->mLastPlayedStageNumber == 0)
			{
				men->buttonTournamentPre->mEnabled = false;
			}
		}

	}
}

void multi_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();

    men->buttonTournament->mTapped = false;
    men->buttonMultiPlayer->mTapped = true;
    men->buttonSurvival->mTapped = false;
    men->buttonWallKick->mTapped = false;
    men->buttonCustomDistance->mTapped = false;

	men->panelSBack->mVisible = true;
	men->labelOnlineScore->mVisible = true;
	men->imageOnlineScore->mVisible = true;
    men->buttonAutoMatch->mVisible = true;
    men->buttonInvite->mVisible = false; // invite-a-friend not wired up to the new match server yet
	


	std::stringstream ss;
	ss << L(STR_MULTIPLAYER_POINTS_PREFIX);
	ss << app->mProfile->mOnlineMedals;

	men->labelOnlineScore->mText = ss.str();
	float tw, th;
	men->mFont->getTextSize(ss.str(), &tw, &th);
	men->labelOnlineScore->mLeft = 0.5 - (tw * 0.5) / men->mWidth;

	men->imageOnlineScore->mLeft = men->labelOnlineScore->mLeft +  tw  / men->mWidth + 0.01;
	men->imageOnlineScore->resize(men->imageOnlineScore->mLeft,men->imageOnlineScore->mTop,men->imageOnlineScore->mWidth,men->imageOnlineScore->mHeight);
}


void survival_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();

	men->buttonTournament->mTapped = false;
	men->buttonMultiPlayer->mTapped = false;
	men->buttonSurvival->mTapped = true;
	men->buttonWallKick->mTapped = false;
    men->buttonCustomDistance->mTapped = false;

	men->panelSBack->mVisible = true;
	men->labelSurvivalRecord->mVisible = true;

	std::stringstream ss;
	ss << L(STR_BEST_RECORD_PREFIX);
	ss << app->mProfile->mBestSurvivalScore;

	men->labelSurvivalRecord->mText = ss.str();
	float tw, th;
	men->mFont->getTextSize(ss.str(), &tw, &th);
	men->labelSurvivalRecord->mLeft = 0.5 - (tw * 0.5) / men->mWidth;
}




void challenge_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);	
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();
	untabplaymenudowncomponents();

	men->buttonScoreModes->mTapped = false;
	men->buttonChallengeModes->mTapped = true;


	men->buttonTournament->mVisible = true;
	men->buttonMultiPlayer->mVisible = true;
	men->buttonSurvival->mVisible = true;
	men->buttonWallKick->mVisible = true;
    men->buttonCustomDistance->mVisible = true;


	tournament_tapped(x, y, u, v, false);
}

void chal_tapped(float x, float y, float u, float v)
{
	challenge_tapped(x,y,u,v,true);
}
void score_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabplaymenusubcomponents();
	untabplaymenudowncomponents();

	men->buttonScoreModes->mTapped = true;
	men->buttonChallengeModes->mTapped = false;


	//men->buttonWallKick->mVisible = true;
	men->buttonRandomShoots->mVisible = true;
	men->buttonHitTargets->mVisible = true;
	//men->buttonCustomDistance->mVisible = true;
	



	hittargets_tapped(x, y, u, v, false);
}



playMenu::playMenu(int w, int h):
	baseMenu(w, h)
{
	mColorOffset = 0.0f;

	mShowGameError = false;

	mOnlineInvites = 0;

	mAlphaDir = -1.0f;
}

void playMenu::createComponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	maps::init();

	float h = 0.5f;
	float w = ((h * (float)mHeight) * 1.0f) / (float)mWidth;

	float bso = 0.02 / renderer::getInstance()->mRatio;


	imageInvites = createColoredImage(0.125, 1.0, 0.1, 0.305, 0.02, "assets/gui/images/message.png");
	imageInvites->setColor(vec4(1.0,1.0,1.0,1.0));
	imageInvites->mLeft = bso;
	imageInvites->resize(imageInvites->mLeft,imageInvites->mTop,imageInvites->mWidth,imageInvites->mHeight);
	imageInvites->mClick = handleInvites_click;

	panelSBack = createPanel(0.4, 1.8, 0.5, 0.47, 0.1);
	labelSdifficulty = createLabel(mFont, 0.5, 0.47, std::string(L(STR_DIFFICULTY_PREFIX)) + L(STR_EASY));

	float wo = 0.0375 / renderer::getInstance()->mRatio;
	float bw = 0.125 / renderer::getInstance()->mRatio;

	buttonDifficultyPre = createButton(0.125, 1.0, panelSBack->mLeft + wo + bw * 0.5f, 0.47f, 0.08f,  "assets/gui/images/left.png", "assets/gui/images/leftdown.png", "assets/gui/images/leftdisabled.png");
	buttonDifficultyPre->mClick = prediff_click;
	buttonDifficultyNext = createButton(0.125, 1.0, panelSBack->mLeft + panelSBack->mWidth - wo - bw * 0.5f, 0.47f, 0.08f,  "assets/gui/images/right.png", "assets/gui/images/rightdown.png", "assets/gui/images/rightdisabled.png");
	buttonDifficultyNext->mClick = nextdiff_click;


	labelSurvivalRecord = createLabel(mFont, 0.5, 0.47, std::string(L(STR_BEST_RECORD_PREFIX)) + "0");
#ifdef IS_IOS
	labelOnlineScore = createLabel(mFont, 0.5, 0.47, std::string(L(STR_MULTIPLAYER_POINTS_PREFIX)) + "0");
#else
    labelOnlineScore = createLabel(mFont, 0.5, 0.41, std::string(L(STR_MULTIPLAYER_POINTS_PREFIX)) + "0");
#endif

	std::vector<std::string> elines;
	elines.push_back(L(STR_CANT_START_MULTIPLAYER));
	elines.push_back(L(STR_PLEASE_TRY_AGAIN_LATER));
	labelGameError = createLabel(mFont, 0.5, 0.41, elines);

	buttonGameError = createButton(0.1f, 2.1f, 0.5, 0.57f, 0.05f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonGameError->mText = L(STR_OK);
	buttonGameError->mVerticalTextOffset = -0.0025f;
	buttonGameError->mClick = errorok_click;

#ifdef IS_IOS
    imageOnlineScore = createImage(0.06, 1.0, 0.5 , 0.47, 0.08f, "assets/gui/images/points.png");
#else
    imageOnlineScore = createImage(0.06, 1.0, 0.5 , 0.41, 0.08f, "assets/gui/images/points.png");
#endif
	

	float bmw = (0.1 * 2.1) / renderer::getInstance()->mRatio;

	buttonAutoMatch = createButton(0.1f, 2.1f, panelSBack->mLeft + bmw, 0.57f, 0.05f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonAutoMatch->mText = L(STR_AUTO_MATCH);
	buttonAutoMatch->mVerticalTextOffset = -0.0025f;
	buttonAutoMatch->mClick = automatch_click;

	buttonInvite = createButton(0.1f, 2.1f, panelSBack->mLeft + panelSBack->mWidth - bmw, 0.57f, 0.05f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonInvite->mText = L(STR_INVITE);
	buttonInvite->mVerticalTextOffset = -0.0025f;
	buttonInvite->mClick = invite_click;


	panelBack = createPanel(0.62, 1.8, 0.5, 0.47, 0.1);


	std::string currentCountry = "US";

	std::stringstream smappath;
	smappath << "assets/maps/";
	smappath << currentCountry;
	smappath << ".png";

	imageStageCountry = createImage(panelBack->mHeight - 0.06, 1.0, 0.5 , 0.5, 0.08f, smappath.str().c_str()); //?????

	std::stringstream sflagpath;
	sflagpath << "assets/flagtextures/";
	sflagpath << currentCountry;
	sflagpath << ".bmp";


	imageCountry = new image(panelBack->mLeft+ 0.02 / renderer::getInstance()->mRatio, panelBack->mTop + 0.02, (1.33 * 0.1) / renderer::getInstance()->mRatio, 0.1, 0.08f);
	imageCountry->setTextureName(0, sflagpath.str());
	engine::getInstance()->mGuiManager->addComponent(imageCountry);

	labelTdifficulty = createLabel(mFont, 0.5, panelBack->mTop + 0.04, std::string(L(STR_DIFFICULTY_PREFIX)) + L(STR_EASY));
	labelTstagenum = createLabel(mFont, 0.5, 0.45, std::string(L(STR_STAGE_PREFIX)) + "1");
	labelTstagenum->mLeft = panelBack->mLeft+ 0.02;
	labelTstagename = createLabel(mFont, 0.5, 0.49, "Los Angles");
	labelTstagename->mLeft = panelBack->mLeft+ 0.02;
	labelTcountryname = createLabel(mFont, 0.5, imageCountry->mTop + imageCountry->mHeight + 0.03, "United States");
	labelTcountryname->mLeft = panelBack->mLeft+ 0.015;

	std::vector<std::string> lines;
	lines.push_back(L(STR_ALL_STAGES));
	lines.push_back(L(STR_COMPLETED));
	labelAllStages = createLabel(mFont, 0.6, panelBack->mTop + 0.04, lines);
	labelAllStages->setTextColor(0.0, 0.6, 1.0, 1.0);
	float tw, th;
	mFont->getTextSize(lines[0], &tw, &th);
	labelAllStages->mLeft = panelBack->mLeft + panelBack->mWidth - 0.04 / renderer::getInstance()->mRatio - tw / mWidth;


	buttonTournamentPre = createButton(0.125, 1.0, panelBack->mLeft + wo + bw * 0.5f, panelBack->mTop + panelBack->mHeight - 0.1, 0.08f,  "assets/gui/images/left.png", "assets/gui/images/leftdown.png", "assets/gui/images/leftdisabled.png");
	buttonTournamentPre->mClick = pretournament_click;
	buttonTournamentNext = createButton(0.125, 1.0, panelBack->mLeft + panelBack->mWidth - wo - bw * 0.5f, panelBack->mTop + panelBack->mHeight - 0.1, 0.08f,  "assets/gui/images/right.png", "assets/gui/images/rightdown.png", "assets/gui/images/rightdisabled.png");
	buttonTournamentNext->mClick = nexttournament_click;


	for (int i = 0; i < 3; i++)
	{
		imageStageIndex[i] = createColoredImage(0.025, 1.0, 0.5 , 0.47, 0.06f - (0.02f * (float)i), "assets/gui/images/point.png");
		imageStageIndex[i]->setColor(vec4(1,0,0,1));
		labelStageIndex[i] = createLabel(mFont,0.55,0.47,"Barcelona");
		labelStageIndex[i]->setTextColor(0.0, 0.6, 1.0, 1.0);
	}


	float pHei = 0.09f;
	float wid = (pHei / renderer::getInstance()->mRatio ) * 1.5f ;
#ifdef IS_IOS
	buttonBack = createButton(pHei, 1.5f, wid ,  pHei * 0.5, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
#else
	buttonBack = createButton(pHei, 1.5f, wid * 0.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
#endif
	buttonBack->setIconTextureName("assets/gui/images/back.png", 0.8, 0.0);
	buttonBack->mClick = playmenuback_click;

	float categoryaspect = 2.1f;
	float wid2 = ((pHei - 0.005) / renderer::getInstance()->mRatio ) * categoryaspect ;


	buttonChallengeModes = createTapButton(pHei - 0.005, categoryaspect, 0.5 - wid2 * 0.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
	buttonChallengeModes->setIconTextureName("assets/gui/images/pageone.png", 0.84, 0.0);
	buttonChallengeModes->mText = "<<           ";
	buttonChallengeModes->mTouchDown = chal_tapped;

	buttonScoreModes = createTapButton(pHei - 0.005, categoryaspect, 0.5 + wid2 * 0.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
	buttonScoreModes->setIconTextureName("assets/gui/images/pagetwo.png", 0.84, 0.0);
	buttonScoreModes->mText = "           >>";
	buttonScoreModes->mTouchDown = score_tapped;


	float hofm = 0.15f;

	float aspect = (renderer::getInstance()->mRatio * 0.16f) / hofm;


	buttonTournament = createTapButton(hofm, aspect, 0.08 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonTournament->mFont = mSmallFont;
	buttonTournament->setIconTextureName("assets/gui/images/cup.png", 0.4, -0.03);
	buttonTournament->mText = L(STR_TOURNAMENT);
	buttonTournament->mTouchDown = tour_tapped;
	buttonTournament->mVerticalTextOffset = hofm * 0.265f;

	buttonMultiPlayer = createTapButton(hofm, aspect, 0.24 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonMultiPlayer->mFont = mSmallFont;
	buttonMultiPlayer->setIconTextureName("assets/gui/images/multiplayer.png", 0.4, -0.03);
	buttonMultiPlayer->mText = L(STR_MULTI_PLAYER);
	buttonMultiPlayer->mTouchDown = multi_tapped;
	buttonMultiPlayer->mVerticalTextOffset = hofm * 0.265f;

	buttonSurvival = createTapButton(hofm, aspect, 0.40 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonSurvival->mFont = mSmallFont;
	buttonSurvival->setIconTextureName("assets/gui/images/survival.png", 0.9, -0.03);
	buttonSurvival->mText = L(STR_SURVIVAL);
	buttonSurvival->mTouchDown = survival_tapped;
	buttonSurvival->mVerticalTextOffset = hofm * 0.265f;

	buttonWallKick = createTapButton(hofm, aspect, 0.56 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonWallKick->mFont = mSmallFont;
	buttonWallKick->setIconTextureName("assets/gui/images/wallkick.png", 0.5, -0.03);
	buttonWallKick->mText = L(STR_WALL_KICK);
	buttonWallKick->mTouchDown = wall_tapped;
	buttonWallKick->mVerticalTextOffset = hofm * 0.265f;

	buttonRandomShoots = createTapButton(hofm, aspect, 0.24 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonRandomShoots->mFont = mSmallFont;
	buttonRandomShoots->setIconTextureName("assets/gui/images/random.png", 0.4, -0.03);
	buttonRandomShoots->mText = L(STR_RANDOM_SHOOTS);
	buttonRandomShoots->mTouchDown = randomshoots_tapped;
	buttonRandomShoots->mVerticalTextOffset = hofm * 0.265f;

	buttonHitTargets = createTapButton(hofm, aspect, 0.08 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonHitTargets->mFont = mSmallFont;
	buttonHitTargets->setIconTextureName("assets/gui/images/target.png", 0.4, -0.03);
	buttonHitTargets->mText = L(STR_HIT_TARGETS);
	buttonHitTargets->mTouchDown = hittargets_tapped;
	buttonHitTargets->mVerticalTextOffset = hofm * 0.265f;

	buttonCustomDistance = createTapButton(hofm, aspect, 0.72 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonCustomDistance->mFont = mSmallFont;
	buttonCustomDistance->setIconTextureName("assets/gui/images/distance.png", 0.48, -0.03);
	buttonCustomDistance->mText = L(STR_DISTANCE);
	buttonCustomDistance->mTouchDown = customdistance_tapped;
	buttonCustomDistance->mVerticalTextOffset = hofm * 0.265f;



	disable();
}

void playMenu::update()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	if (app->mGui->mCurrentMenuEnum == gui::PlayMenu && buttonTournament->mTapped)
	{
		mColorOffset += renderer::getInstance()->mDeltaTime * 0.75f;

		int ic = mColorOffset;

		mColorOffset = mColorOffset - ic;

		float scaledOffset = mColorOffset * 2.0f;

		float r = scaledOffset;
		if (scaledOffset >= 1.0f)
		{
			r = 2.0 - scaledOffset;
		}

		int stagein = app->mProfile->mLastPlayedStageNumber % ((MAX_MAPS * 3) - 2);
		int innerindex = stagein % 3;
		for (int i = 0; i < 3; i++)
		{

			if (i == innerindex)
				imageStageIndex[i]->setColor(vec4(r ,0.6 + r * 0.4,1,1));


		}
	}

	if (imageInvites != NULL)
	if (imageInvites->mVisible)
	{
		float currentalpha = imageInvites->mColor[3];
		currentalpha += renderer::getInstance()->mDeltaTime * 0.75f * mAlphaDir;
		if (currentalpha < 0.3)
		{
			mAlphaDir = 1.0;
			currentalpha = 0.3f;
		}
		if (currentalpha > 1.0)
		{
			mAlphaDir = -1.0;
			currentalpha = 1.0f;
		}


		imageInvites->setColor(vec4(1.0,1.0,1.0,currentalpha));
	}
}

void playMenu::onLanguageChanged()
{	


}


void playMenu::enable()
{
	if (!mEnabled) 
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);		
		mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mEnabled = true;



		men->buttonPlay->mVisible = true;
		men->buttonPurchase->mVisible = true;	
		men->imageBottomBack->mVisible = true;	
		men->imageTopBack->mVisible = true;	
		men->imageGold->mVisible = true;	
		men->labelGold->mVisible = true;	


		buttonBack->mVisible = true;		
		buttonChallengeModes->mVisible = true;	
		buttonScoreModes->mVisible = true;	

		if (mOnlineInvites > 0)
			imageInvites->mVisible = true;

		challenge_tapped(0, 0, 0, 0, false);



	}
}

void playMenu::disable()
{
	if (mEnabled)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);		
		mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mEnabled = false;


		men->buttonPlay->mVisible = false;
		men->buttonPurchase->mVisible = false;
		men->imageBottomBack->mVisible = false;	
		men->imageTopBack->mVisible = false;
		men->imageGold->mVisible = false;	
		men->labelGold->mVisible = false;	

		buttonBack->mVisible = false;	
		buttonChallengeModes->mVisible = false;	
		buttonScoreModes->mVisible = false;	



		untabplaymenusubcomponents();
		untabplaymenudowncomponents();

		
		imageInvites->mVisible = false;
		

	}
}

void playMenu::back()
{
	playmenuback_click(0, 0, 0, 0);
}



