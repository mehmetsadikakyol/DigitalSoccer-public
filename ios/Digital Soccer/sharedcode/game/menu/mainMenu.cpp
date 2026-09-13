
#include "mainMenu.h"
#include "playMenu.h"
#include "../footballCraftApp.h"
#include "../localization.h"
#include "../maps.h"
#include "../../msA/Util/profileRepository.h"
#include "../../msA/Graphics/shaderDB.h"
#include <sstream>


void mainMenu::updateGoldLabel()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	float wid2 = (0.05f / renderer::getInstance()->mRatio ) * 1.0f ;
	float wid = (0.09f / renderer::getInstance()->mRatio ) * 1.5f ;
	
	std::stringstream sgold;
	sgold << app->mProfile->mGold;
	labelGold->mText = sgold.str();

	float sw, sh;
	mFont->getTextSize(sgold.str(), &sw, &sh);

#ifdef IS_IOS
	labelGold->mLeft = 1.0 - wid * 1.5 - wid2 * 1.5f - (sw / mWidth);
	imageGold->mLeft = 1.0 - wid * 1.5 - wid2 * 1.25;
#else
	labelGold->mLeft = 1.0 - wid - wid2 * 1.5f - (sw / mWidth);
	imageGold->mLeft = 1.0 - wid - wid2 * 1.25;
#endif

	if (dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu)) != NULL)
	{
		if (dynamic_cast<storeMenu*>(app->mGui->getMenu(gui::StoreMenu))->mEnabled)
		{
			labelGold->mLeft += wid;
			imageGold->mLeft += wid;
		}
	}
	imageGold->resize(imageGold->mLeft,imageGold->mTop,imageGold->mWidth,imageGold->mHeight);

}


void signin_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->reqSignOperation = 1;

	#if defined(IS_ANDROID)//pirpir
	engine::getInstance()->pause();
	#endif
	shaderDB::setScreenFactor(1.0);
}

void signout_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->reqSignOperation = 2;
}


void mainmenuback_click(float x, float y, float u, float v)
{
#ifndef IS_IOS
   askForExit();
#else
    footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
    mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
    
    engine::getInstance()->pause();
    men->panelPopUpBack->mVisible = true;
    men->labelTellFriends->mVisible = true;
    men->buttonTellFriends->mVisible = true;
    
    if (!engine::getInstance()->mSoundManager->isSoundPlaying(13))
        engine::getInstance()->mSoundManager->playSound(13);
#endif
  
	
}

void bestgoals_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::BestGoalsMenu);
   
}

void purchase_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::StoreMenu);
   
}

void profile_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::ProfileMenu);
   
}

void play_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	engine::getInstance()->mSoundManager->playSound(0);

	
	if (app->mGui->mCurrentMenuEnum == gui::PlayMenu)
	{
		playMenu* men = dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu));
		bool lobbywaiting = false;
		if (men->buttonScoreModes->mTapped)
		{
			if (men->buttonRandomShoots->mTapped)
			{
				app->mGameMode = footballCraftApp::FreeShotsMode;
			}
			else if (men->buttonHitTargets->mTapped)
			{
				app->mGameMode = footballCraftApp::HitTargetsMode;
			}
		}
		else
		{
			if (men->buttonSurvival->mTapped)
			{
				app->mSurvivalGoalCount = 0;
				app->mRemainingShoots = 5;
				app->mGameMode = footballCraftApp::SurvivalMode;
			}
			else if (men->buttonMultiPlayer->mTapped)
			{
				lobbywaiting = true;
				app->mGameMode = footballCraftApp::OnlineMode;
#ifdef IS_ANDROID
				automatch_click(0,0,0,0);
#else
                invite_click(0,0,0,0);
#endif
			}
			else if (men->buttonTournament->mTapped)
			{
				app->mCurrentStageIndex = 0;
				app->mGameMode = footballCraftApp::TournamentMode;
			}
			else if (men->buttonWallKick->mTapped)
			{
				app->mGameMode = footballCraftApp::WallKickMode;
			}
			else if (men->buttonCustomDistance->mTapped)
			{
				app->mGameMode = footballCraftApp::CustonDistanceMode;
			}
		}
		
		if (!lobbywaiting)
		{
			app->mLoadType = footballCraftApp::GameLoading;
			app->mGameStatus = footballCraftApp::LoadingStatus;
	
			engine::getInstance()->renderCountOfInitialImage = 0;

			app->disableMenu();
		}
	}
	else
	{		
		if (app->mProfile->mPlayedTutorial == 0)
		{
			app->mGameMode = footballCraftApp::TutorialMode;

			app->mLoadType = footballCraftApp::GameLoading;
			app->mGameStatus = footballCraftApp::LoadingStatus;
	
			engine::getInstance()->renderCountOfInitialImage = 0;

			app->disableMenu();
		}
		else
		{
		
			app->mGui->setMenu(gui::PlayMenu);
		}
	}
}



void highscores_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);
    footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
    mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

#ifdef IS_IOS
    
    if (app->mSignedIn == 0)
    {
        askForConnect();
        return;
    }
#endif


	men->panelPopUpBack->mVisible = true;
	men->gameServiceInfo->mVisible = true;
	men->buttonAchivements->mVisible = true;
	men->buttonLeaderboards->mVisible = true;
	men->buttonCloseGameService->mVisible = true;
	men->imageLineGameService->mVisible = true;


	engine::getInstance()->pause();

	if (!engine::getInstance()->mSoundManager->isSoundPlaying(13))
		engine::getInstance()->mSoundManager->playSound(13);
}

void achivements_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	if (app->mSignedIn == 1)
	{
		app->reqHighScores = 2;
	}
	else
		app->reqSignOperation = 1;

	engine::getInstance()->mSoundManager->pauseLoopedSounds();
}

void leaderboards_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	if (app->mSignedIn == 1)
	{
		app->reqHighScores = 1;
	}
	else
		app->reqSignOperation = 1;

	engine::getInstance()->mSoundManager->pauseLoopedSounds();
}


void moreapps_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	app->reqMoreapps = 1;
	#if defined(IS_ANDROID)//pirpir
	engine::getInstance()->pause();
	#endif

}



void installfreeyes_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	men->buttonYes->mVisible = false;
	men->buttonNo->mVisible = false;
	men->panelPopUpBack->mVisible = false;
	men->exitInfo->mVisible = false;

	app->reqExit = 3;
}


void dailybonus_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	engine::getInstance()->pause();

	men->panelDailyBonus->mVisible = true;
	men->buttonDailyBonusClose->mVisible = true;
	men->labelDailyBonus->mVisible = true;
	men->imageDaliyBonusHeaderLine->mVisible = true;


	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 4; j++)		
			men->imageSquareLines[i][j]->mVisible = true;

		men->labelDays[i]->mVisible = true;
		men->labelBonuses[i]->mVisible = true;
		men->imageBonuses[i]->mVisible = true;
		
		if (app->mProfile->mRewardedDays[i] > 0)
		{
			men->imageCheckedBonuses[i]->mVisible = true;		
		}
		else
		{
			if (app->mProfile->mPlayedDayCount > i)
			{
				men->buttonCollectBonuses[i]->mVisible = true;
			}
			else
			{
				men->labelTimeLeft[i]->mVisible = true;
			}
			
		}
			
	}	

	if (!engine::getInstance()->mSoundManager->isSoundPlaying(13))
		engine::getInstance()->mSoundManager->playSound(13);
	
}


void gameserviceesclose_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	engine::getInstance()->resume();

	men->panelPopUpBack->mVisible = false;
	men->gameServiceInfo->mVisible = false;
	men->buttonAchivements->mVisible = false;
	men->buttonLeaderboards->mVisible = false;
	men->buttonCloseGameService->mVisible = false;
	men->imageLineGameService->mVisible = false;

}

void dailybonusclose_click(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	engine::getInstance()->resume();

	men->panelDailyBonus->mVisible = false;
	men->buttonDailyBonusClose->mVisible = false;
	men->labelDailyBonus->mVisible = false;
	men->imageDaliyBonusHeaderLine->mVisible = false;

	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 4; j++)		
			men->imageSquareLines[i][j]->mVisible = false;

		men->labelDays[i]->mVisible = false;
		men->labelBonuses[i]->mVisible = false;
		men->imageBonuses[i]->mVisible = false;
		men->labelTimeLeft[i]->mVisible = false;
		men->buttonCollectBonuses[i]->mVisible = false;	
		men->imageCheckedBonuses[i]->mVisible = false;
		
		
			
	}
	
}


void collect1_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mProfile->mRewardedDays[0] = 1;
	app->mProfile->mGold += 10000;
	men->updateGoldLabel();

	app->mProfile->saveProfile();

	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 4; j++)		
			men->imageSquareLines[i][j]->mVisible = false;

		men->labelDays[i]->mVisible = false;
		men->labelBonuses[i]->mVisible = false;
		men->imageBonuses[i]->mVisible = false;
		men->labelTimeLeft[i]->mVisible = false;
		men->buttonCollectBonuses[i]->mVisible = false;	
		men->imageCheckedBonuses[i]->mVisible = false;
	}

	dailybonus_click(x,y,u,v);
}

void collect2_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mProfile->mRewardedDays[1] = 1;
	app->mProfile->mGold += 20000;
	men->updateGoldLabel();

	app->mProfile->saveProfile();

	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 4; j++)		
			men->imageSquareLines[i][j]->mVisible = false;

		men->labelDays[i]->mVisible = false;
		men->labelBonuses[i]->mVisible = false;
		men->imageBonuses[i]->mVisible = false;
		men->labelTimeLeft[i]->mVisible = false;
		men->buttonCollectBonuses[i]->mVisible = false;	
		men->imageCheckedBonuses[i]->mVisible = false;
	}

	dailybonus_click(x,y,u,v);
}

void collect3_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mProfile->mRewardedDays[2] = 1;
	app->mProfile->mGold += 30000;
	men->updateGoldLabel();

	app->mProfile->saveProfile();

	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 4; j++)		
			men->imageSquareLines[i][j]->mVisible = false;

		men->labelDays[i]->mVisible = false;
		men->labelBonuses[i]->mVisible = false;
		men->imageBonuses[i]->mVisible = false;
		men->labelTimeLeft[i]->mVisible = false;
		men->buttonCollectBonuses[i]->mVisible = false;	
		men->imageCheckedBonuses[i]->mVisible = false;
	}

	dailybonus_click(x,y,u,v);
}

void collect4_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mProfile->mRewardedDays[3] = 1;
	app->mProfile->mGold += 40000;
	men->updateGoldLabel();

	app->mProfile->saveProfile();

	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 4; j++)		
			men->imageSquareLines[i][j]->mVisible = false;

		men->labelDays[i]->mVisible = false;
		men->labelBonuses[i]->mVisible = false;
		men->imageBonuses[i]->mVisible = false;
		men->labelTimeLeft[i]->mVisible = false;
		men->buttonCollectBonuses[i]->mVisible = false;	
		men->imageCheckedBonuses[i]->mVisible = false;
	}

	dailybonus_click(x,y,u,v);
}

void collect5_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mProfile->mRewardedDays[4] = 1;
	app->mProfile->mGold += 50000;
	men->updateGoldLabel();

	app->mProfile->saveProfile();

	for (int i = 0; i < 5; i++)
	{
		for (int j = 0; j < 4; j++)		
			men->imageSquareLines[i][j]->mVisible = false;

		men->labelDays[i]->mVisible = false;
		men->labelBonuses[i]->mVisible = false;
		men->imageBonuses[i]->mVisible = false;
		men->labelTimeLeft[i]->mVisible = false;
		men->buttonCollectBonuses[i]->mVisible = false;	
		men->imageCheckedBonuses[i]->mVisible = false;
	}

	dailybonus_click(x,y,u,v);
}


void giftclose_click(float x, float y, float u, float v, bool playsound)
{
	if (playsound)
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	engine::getInstance()->resume();

	men->panelGift->mVisible = false;
	men->buttonGiftClose->mVisible = false;

	for (int i = 0; i < 4; i++)
	{		
		if (i < 3)
		{
			men->imageGiftLines[i]->mVisible = false;
		}

		men->imageCompanies[i]->mVisible = false;
		men->imageCompBonuses[i]->mVisible = false;
		men->labelCompBonuses[i]->mVisible = false;
		men->buttonCompBonuses[i]->mVisible = false;
		men->labelCompanies[i]->mVisible = false;
		men->imageCheckedCompBonuses[i]->mVisible = false;
		
	}
	
}

void gifclose_click(float x, float y, float u, float v)
{
	giftclose_click(x, y, u, v, true);
}

void gift_click(float x, float y, float u, float v, bool playsound)
{
	if (playsound)
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));



	men->panelGift->mVisible = true;
	men->buttonGiftClose->mVisible = true;

	for (int i = 0; i < 4; i++)
	{		
		if (i < 3)
		{
			men->imageGiftLines[i]->mVisible = true;
		}

		men->imageCompanies[i]->mVisible = true;
		men->imageCompBonuses[i]->mVisible = true;
		men->labelCompBonuses[i]->mVisible = true;		
		men->labelCompanies[i]->mVisible = true;

		if (i == 0)
		{
			if (app->mProfile->mFacebookLiked == 0)
				men->buttonCompBonuses[i]->mVisible = true;
			else
				men->imageCheckedCompBonuses[i]->mVisible = true;
		}
		if (i == 1)
		{
			if (app->mProfile->mTwitterFollowed == 0)
				men->buttonCompBonuses[i]->mVisible = true;
			else
				men->imageCheckedCompBonuses[i]->mVisible = true;
		}
		if (i == 2)
		{
			if (app->mProfile->mYoutubeSubscribed == 0)
				men->buttonCompBonuses[i]->mVisible = true;
			else
				men->imageCheckedCompBonuses[i]->mVisible = true;
		}
		if (i == 3)
		{
			if (profileRepository::getAdvertisementReady(2) != 0)
				men->buttonCompBonuses[i]->mVisible = true;
			//else
				//men->imageCheckedCompBonuses[i]->mVisible = true;
		}
		
		
		
	}

	bool willplaysound = false;
	if (!app->mGamePaused)
		willplaysound = true;

	
	engine::getInstance()->pause();
	
	if (willplaysound)
		engine::getInstance()->mSoundManager->playSound(13);
}

void gif_click(float x, float y, float u, float v)
{
	gift_click(x,y,u,v,true);
}

void facelike_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mLikeOperation = app->reqLikePages  = 1;
	
	engine::getInstance()->mSoundManager->pauseLoopedSounds();


}
void twitterfollow_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mLikeOperation = app->reqLikePages  = 2;

	engine::getInstance()->mSoundManager->pauseLoopedSounds();

}
void youtubesubs_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mLikeOperation = app->reqLikePages  = 3;

	engine::getInstance()->mSoundManager->pauseLoopedSounds();

}
void watchvideo_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	
	profileRepository::setAdvertisementReady(2, 0);	

	// todo where gold plus
	engine::getInstance()->mSoundManager->pauseLoopedSounds();
	app->reqWatchVideo = 1;




}

void saveload_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	//app->reqShare = 1;

	
	if (app->mSignedIn == 1)
	{
        engine::getInstance()->pause();
#ifdef IS_ANDROID
		app->reqSaveLoad = 1;
#else
		men->panelSaveLoadBack->mVisible = true;
		men->buttonCloseSavedGames->mVisible = true;
		men->labelSavedGameHeader->mVisible = true;
		men->buttonSaveNewName->mVisible = true;

		for (int i = 0; i < MAX_SAVED_GAME; i++)
		{
			men->imageSaveLoadLines[i]->mVisible = true;
		
			if (app->mProfile->mSavedGames[i].mValid)
			{
				men->labelSavedDate[i]->mVisible = true;
				men->labelSavedName[i]->mVisible = true;
				men->buttonLoadSavedGame[i]->mVisible = true;
			}
		}
        
        engine::getInstance()->mSoundManager->playSound(13);
#endif
	}
	else
	{
		app->reqSignOperation = 1;
		#if defined(IS_ANDROID)//pirpir
            engine::getInstance()->pause();
			shaderDB::setScreenFactor(1.0);
        #else 
            askForConnect();
		#endif
	}
	
}

void savedgamesclose_click(float x, float y, float u, float v, bool playSound)
{
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	engine::getInstance()->resume();

	men->panelSaveLoadBack->mVisible = false;
	men->buttonCloseSavedGames->mVisible = false;
	men->labelSavedGameHeader->mVisible = false;
	men->buttonSaveNewName->mVisible = false;
	

	for (int i = 0; i < MAX_SAVED_GAME; i++)
	{
		men->imageSaveLoadLines[i]->mVisible = false;
		men->labelSavedDate[i]->mVisible = false;
		men->labelSavedName[i]->mVisible = false;
		men->buttonLoadSavedGame[i]->mVisible = false;
	}
}

void sgamesclose_click(float x, float y, float u, float v)
{
	savedgamesclose_click(x,y,u,v,true);
}

void savenewgame_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	engine::getInstance()->mSoundManager->playSound(0);
	
	app->reqSave = 1;

	savedgamesclose_click(x,y,u,v,false);

}
void load1_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	engine::getInstance()->mSoundManager->playSound(0);
	
	app->mRequestedSavedGameName = app->mProfile->mSavedGames[0].mFileName;
	app->reqLoad = 1;
	

	savedgamesclose_click(x,y,u,v,false);
}

void load2_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	engine::getInstance()->mSoundManager->playSound(0);
	
	app->mRequestedSavedGameName = app->mProfile->mSavedGames[1].mFileName;
	app->reqLoad = 1;
	

	savedgamesclose_click(x,y,u,v,false);
}

void load3_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	engine::getInstance()->mSoundManager->playSound(0);
	
	app->mRequestedSavedGameName = app->mProfile->mSavedGames[2].mFileName;
	app->reqLoad = 1;
	

	savedgamesclose_click(x,y,u,v,false);

}

void load4_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	engine::getInstance()->mSoundManager->playSound(0);
	
	app->mRequestedSavedGameName = app->mProfile->mSavedGames[3].mFileName;
	app->reqLoad = 1;
	

	savedgamesclose_click(x,y,u,v,false);

}

void load5_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	engine::getInstance()->mSoundManager->playSound(0);
	
	app->mRequestedSavedGameName = app->mProfile->mSavedGames[4].mFileName;
	app->reqLoad = 1;
	

	savedgamesclose_click(x,y,u,v,false);

}

void installfreeno_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
#ifndef IS_IOS
    app->reqExit = 2;

    mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
    men->panelPopUpBack->mVisible = false;
    men->labelTellFriends->mVisible = false;
    men->buttonTellFriends->mVisible = false;

    men->buttonYes->mVisible = false;
 	men->buttonNo->mVisible = false;
    men->exitInfo->mVisible = false;

    engine::getInstance()->resume();
#else
    mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

    men->panelPopUpBack->mVisible = false;
    men->labelTellFriends->mVisible = false;
    men->buttonTellFriends->mVisible = false;

    engine::getInstance()->resume();
#endif

}

void exitfromgame_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	//only chartoost
	if ( profileRepository::getAdvertisementReady(1) == 1)
	{
		men->buttonYes->mClick = installfreeyes_click;

		men->buttonNo->mClick = installfreeno_click;

		men->exitInfo->mText = L(STR_INSTALL_FREE_GAME);

		float w, h;
		men->mFont->getTextSize(men->exitInfo->mText, &w, &h);
		float x = 0.5 - (w /  (float)men->mWidth) * 0.5;
		men->exitInfo->mLeft = x;


	}
	else
	{
		men->exitInfo->mVisible = false;
		men->buttonYes->mVisible = false;
		men->buttonNo->mVisible = false;

		men->labelTellFriends->mVisible = true;
		men->buttonTellFriends->mVisible = true;

	}

}

void rateyes_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	men->panelPopUpBack->mVisible = false;
	men->rateInfo->mVisible = false;
	men->buttonRateYes->mVisible = false;
	men->buttonRateNo->mVisible = false;

	app->mLikeOperation = app->reqLikePages  = 4;
	
	engine::getInstance()->mSoundManager->pauseLoopedSounds();
}

void externalads_click(float x, float y, float u, float v)
{

    footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

    app->reqLikePages  = 5;

    engine::getInstance()->mSoundManager->pauseLoopedSounds();
}

void rateno_click(float x, float y, float u, float v)
{
	engine::getInstance()->resume();

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	men->panelPopUpBack->mVisible = false;
	men->rateInfo->mVisible = false;
	men->buttonRateYes->mVisible = false;
	men->buttonRateNo->mVisible = false;


}


void dontexitfromgame_click(float x, float y, float u, float v)
{
	engine::getInstance()->resume();

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	men->buttonYes->mVisible = false;
	men->buttonNo->mVisible = false;
	men->panelPopUpBack->mVisible = false;
	men->exitInfo->mVisible = false;
}

void askForRate()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	int period = 25;
	if (app->mProfile->mRatedUs == 0)
	if (app->mProfile->mAskedForRateCount < app->mProfile->mTotalShots / period)
	{
		app->mProfile->mAskedForRateCount = app->mProfile->mTotalShots / period;
		app->mProfile->saveProfile();

		engine::getInstance()->pause();
		men->rateInfo->mVisible = true;
		men->buttonRateYes->mVisible = true;
		men->buttonRateNo->mVisible = true;
		men->panelPopUpBack->mVisible = true;
	}


}

void soundoff_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mProfile->mSound = 0;

	engine::getInstance()->mSoundManager->setEnabled(false);

	app->mProfile->saveProfile();

	men->buttonSoundOff->mVisible = false;
	men->buttonSoundOn->mVisible = true;
	

}

void soundon_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mProfile->mSound = 1;

	engine::getInstance()->mSoundManager->setEnabled(true);

	app->mProfile->saveProfile();

	men->buttonSoundOff->mVisible = true;
	men->buttonSoundOn->mVisible = false;

	if (!engine::getInstance()->mSoundManager->isSoundPlaying(13))
        engine::getInstance()->mSoundManager->playSound(13);
}


void connectok_click(float x, float y, float u, float v)
{
    engine::getInstance()->resume();
    
    footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
    mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
    
    men->connectInfo->mVisible = false;
    men->buttonConnectInfoOk->mVisible = false;
    men->panelPopUpBack->mVisible = false;

    
    
}

void askForConnect()
{
    footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
    mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
    
    
            
    engine::getInstance()->pause();
    
    men->connectInfo->mVisible = true;
    men->buttonConnectInfoOk->mVisible = true;
    men->panelPopUpBack->mVisible = true;

}

void askForExit()
{
	engine::getInstance()->pause();

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	men->exitInfo->mText = L(STR_EXIT_FROM_GAME);
	men->buttonYes->mClick = exitfromgame_click;
	men->buttonNo->mClick = dontexitfromgame_click;

	men->buttonYes->mVisible = true;
	men->buttonNo->mVisible = true;
	men->panelPopUpBack->mVisible = true;
	men->exitInfo->mVisible = true;
}


mainMenu::mainMenu(int w, int h):
	baseMenu(w, h)
{	
	buttonSignIn = NULL;
	buttonDailyBonusClose = NULL;

	mFirstYear = -1;
}

void mainMenu::update()
{
	int year, mon, day;
	profileRepository::getDate(&year, &mon, &day);
	int h, m, s;
	profileRepository::getTime(&h, &m, &s);

	if (year == 0)
		return;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	if (app->mProfile->mFirstPlayedTime.compare("null") == 0)
	{
		int ho, mo, so;
		profileRepository::getTime(&ho, &mo, &so);
		std::stringstream time;
		time << ho;
		time << ":";
		time << mo;
		time << ":";
		time << so;

		app->mProfile->mFirstPlayedTime = time.str();
		app->mProfile->saveProfile();


	}
	if (app->mProfile->mFirstPlayedDate.compare("null") == 0)
	{
		int ye, me, de;
		profileRepository::getDate(&ye, &me, &de);
		std::stringstream date;
		date << de;
		date << ":";
		date << me;
		date << ":";
		date << ye;

		app->mProfile->mFirstPlayedDate = date.str();
		app->mProfile->saveProfile();


	}


	if (mFirstYear == -1)
	{
		profileRepository::getDateFromString(app->mProfile->mFirstPlayedDate, &mFirstYear, &mFirstMonth, &mFirstDay);
		profileRepository::getTimeFromString(app->mProfile->mFirstPlayedTime, &mFirstHour, &mFirstMinute, &mFirstSecond);
	}
	int totalseconds = profileRepository::getDayDiff(year, mon, day, h, m, s, mFirstYear, mFirstMonth, mFirstDay, mFirstHour, mFirstMinute, mFirstSecond);


	

	

	for (int i = 0; i < 5; i++)
	{		

		if (app->mProfile->mRewardedDays[i] == 0 && app->mProfile->mPlayedDayCount <= i)
		{
		

			
			int totalsecs = ((1 + i) * 24) * 3600 + totalseconds;

			if (totalsecs >= 0)
			{
				h = totalsecs / 3600;
				totalsecs = totalsecs % 3600;
				m = totalsecs / 60;
				s = totalsecs % 60;

				std::stringstream stime;
				stime << h;
				stime << ":";
				stime << m;
				stime << ":";
				stime << s;

				labelTimeLeft[i]->mText = stime.str();	
			}
			else
			{
				app->mProfile->mPlayedDayCount = i + 1;
				app->mProfile->saveProfile();
				if (buttonDailyBonusClose->mVisible == true)
				{
					dailybonus_click(0,0,0,0);
				}
				
			}

		}
	}

}

void mainMenu::createComponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	float h = 0.5f;
	float w = ((h * (float)mHeight) * 1.0f) / (float)mWidth;

	
	float hofm = 0.15f;

	float aspect = (renderer::getInstance()->mRatio * 0.2f) / hofm;



	

	buttonPlay = createButton(hofm, aspect, 0.9 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonPlay->setIconTextureName("assets/gui/images/play.png", 0.45, -0.03);
	buttonPlay->mText = L(STR_PLAY);
	buttonPlay->mClick = play_click;
	buttonPlay->mVerticalTextOffset = hofm * 0.275f;
	
	buttonHighScores = createButton(hofm, aspect, 0.7 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/mbuttondown.png");
	
	
#if defined(IS_ANDROID) | defined(IS_PC)
	buttonHighScores->mText = "Google Play";
	buttonHighScores->setIconTextureName("assets/gui/images/googleplay.png", 0.45, -0.03);
#else
	buttonHighScores->mText = "Game Center";
	buttonHighScores->setIconTextureName("assets/gui/images/gamecenter.png", 0.45, -0.03);
#endif
	buttonHighScores->mClick = highscores_click;
	buttonHighScores->mVerticalTextOffset = hofm * 0.275f;
	

	buttonMoreApps = createButton(hofm, aspect, 0.5 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/mbuttondown.png");
	buttonMoreApps->setIconTextureName("assets/gui/images/othergames.png", 0.4, -0.03);
	buttonMoreApps->mText = L(STR_OTHER_GAMES);
	buttonMoreApps->mClick = moreapps_click;
	buttonMoreApps->mVerticalTextOffset = hofm * 0.25f;

	buttonBestGoals = createButton(hofm, aspect, 0.3 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/mbuttondown.png");
	buttonBestGoals->setIconTextureName("assets/gui/images/ball.png", 0.4, -0.03);
	buttonBestGoals->mText = L(STR_BEST_GOALS);
	buttonBestGoals->mClick = bestgoals_click;
	buttonBestGoals->mVerticalTextOffset = hofm * 0.25f;
	
	buttonPlayerProfile = createButton(hofm, aspect, 0.1 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/mbuttondown.png");
	buttonPlayerProfile->setIconTextureName("assets/gui/images/profile.png", 0.4, -0.03);
	buttonPlayerProfile->mText = L(STR_PROFILE);
	buttonPlayerProfile->mClick = profile_click;
	buttonPlayerProfile->mVerticalTextOffset = hofm * 0.25f;
	
	imageTopBack = createImage(0.09f, (1.0f / 0.09f) * renderer::getInstance()->mRatio, 0.5 , 0.045, 0.09f,  "assets/gui/images/mbutton.png");
	imageBottomBack = createImage(hofm, (1.0f / hofm) * renderer::getInstance()->mRatio, 0.5 ,1.0 -  hofm * 0.5f, 0.09f,  "assets/gui/images/mbutton.png");

	float wid = (0.09f / renderer::getInstance()->mRatio ) * 1.5f ;
	buttonBack = createButton(0.09f, 1.5f, wid * 0.5f ,  0.045, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
#ifndef IS_IOS
    buttonBack->setIconTextureName("assets/gui/images/back.png", 0.8, 0.0);
#else
    buttonBack->setIconTextureName("assets/gui/images/ddsupport.png", 0.95, 0.0);
#endif

	buttonBack->mClick = mainmenuback_click;

#ifdef IS_IOS
	buttonPurchase = createButton(0.09f, 1.5f, 1.0 - wid ,  0.045, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
#else
	buttonPurchase = createButton(0.09f, 1.5f, 1.0 - wid * 0.5f ,  0.045, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
#endif
	buttonPurchase->setIconTextureName("assets/gui/images/plus.png", 0.7, 0.0);
	buttonPurchase->mClick = purchase_click;
	
	float wid2 = (0.05f / renderer::getInstance()->mRatio ) * 1.0f ;
#ifdef IS_IOS
	imageGold = createImage(0.05, 1.0, 1.0 - wid * 1.5 - wid2 * 0.75,  0.045, 0.07f,  "assets/gui/images/gold.png");
#else
	imageGold = createImage(0.05, 1.0, 1.0 - wid - wid2 * 0.75,  0.045, 0.07f,  "assets/gui/images/gold.png");
#endif

	labelGold = createLabel(mFont, 0.8, 0.045, "12818");	
	labelGold->setTextColor(1.0, 0.86, 0.54, 1.0);
	updateGoldLabel();
	
	
	float bso = 0.02 / renderer::getInstance()->mRatio;

	buttonSignIn = createGameButton(0.09f, 2.5858f, 0.08f, 0.17f, 0.08f);
	buttonSignIn->mLeft = bso;
	buttonSignIn->resize(buttonSignIn->mLeft,buttonSignIn->mTop,buttonSignIn->mWidth,buttonSignIn->mHeight);
	buttonSignIn->setTextureName(0, "assets/gui/images/signin.png");
	buttonSignIn->setDownTextureName("assets/gui/images/signin.png");
	buttonSignIn->updateUV(0.0, 0.0,1.0, 0.3868);
	buttonSignIn->setDefaultUV(0.0, 0.0,1.0, 0.3868);
	//buttonSignIn->setDownUV(0.0, 0.5,1.0, 0.8868); // becouse of flick
	buttonSignIn->setDownUV(0.0, 0.0,1.0, 0.3868);
	buttonSignIn->mClick = signin_click;

	buttonSignOut = createGameButton(0.09f, 2.5858f, 0.08f, 0.17f, 0.08f);
	buttonSignOut->mLeft = bso;
	buttonSignOut->resize(buttonSignOut->mLeft,buttonSignOut->mTop,buttonSignOut->mWidth,buttonSignOut->mHeight);
	buttonSignOut->setTextureName(0, "assets/gui/images/signout.png");
	buttonSignOut->setDownTextureName("assets/gui/images/signout.png");
	buttonSignOut->updateUV(0.0, 0.0,1.0, 0.3868);
	buttonSignOut->setDefaultUV(0.0, 0.0,1.0, 0.3868);
	buttonSignOut->setDownUV(0.0, 0.5,1.0, 0.8868);
	buttonSignOut->mClick = signout_click;


	panelPopUpBack = new panel(0.25f, 0.3f, 0.5f, 0.4f, 0.005f );
	panelPopUpBack->mEnabledOnPause = true;
	engine::getInstance()->mGuiManager->addComponent(panelPopUpBack);

	exitInfo =  createLabel(mFont, 0.5, 0.42, L(STR_EXIT_FROM_GAME));
	exitInfo->mEnabledOnPause = true;

	buttonYes = createButton(0.1f, 2.1f, 0.59f, 0.58f, 0.0005f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonYes->mText = L(STR_YES);
	buttonYes->mEnabledOnPause = true;
	buttonYes->mClick = exitfromgame_click;

	buttonNo = createButton(0.1f, 2.1f, 0.41f, 0.58f, 0.0005f,  "assets/gui/images/mbutton.png", "assets/gui/images/mbuttondown.png");
	buttonNo->mText = L(STR_NO);
	buttonNo->mEnabledOnPause = true;
	buttonNo->mClick = dontexitfromgame_click;

	buttonRateYes = createButton(0.1f, 2.1f, 0.59f, 0.58f, 0.0005f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonRateYes->mText = L(STR_YES);
	buttonRateYes->mEnabledOnPause = true;
	buttonRateYes->mClick = rateyes_click;

	buttonRateNo = createButton(0.1f, 2.1f, 0.41f, 0.58f, 0.0005f,  "assets/gui/images/mbutton.png", "assets/gui/images/mbuttondown.png");
	buttonRateNo->mText = L(STR_NOT_NOW);
	buttonRateNo->mEnabledOnPause = true;
	buttonRateNo->mClick = rateno_click;
	
	std::vector<std::string> linesrate;
#ifdef PRIZE_ENABLED_FOR_RATE
	linesrate.push_back("Would you like rate");
	linesrate.push_back("Digital Soccer and");
	linesrate.push_back("gain 50000 gold now?");
#else
	linesrate.push_back("Developer need your assistance");
	linesrate.push_back("to make a better game.Would you");
	linesrate.push_back("like to rate Digital Soccer now?");
#endif
	rateInfo = createLabel(mFont, 0.5, 0.37, linesrate);
	rateInfo->mEnabledOnPause = true;
    
    buttonConnectInfoOk = createButton(0.1f, 2.1f, 0.5f, 0.58f, 0.0005f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
    buttonConnectInfoOk->mText = L(STR_OK);
    buttonConnectInfoOk->mEnabledOnPause = true;
    buttonConnectInfoOk->mClick = connectok_click;
  
    std::vector<std::string> lineconnect;
    lineconnect.push_back("You have to sign in");
    lineconnect.push_back("with your Game Center account");
    lineconnect.push_back("to access this feature.");
    connectInfo = createLabel(mFont, 0.5, 0.37, lineconnect);
    connectInfo->mEnabledOnPause = true;
    
    

#if defined(IS_ANDROID) | defined(IS_PC)
	gameServiceInfo = createLabel(mBiggerFont, 0.5, 0.37, "Google Play");
#else
	gameServiceInfo = createLabel(mBiggerFont, 0.5, 0.37, "Game Center");
#endif
	gameServiceInfo->mEnabledOnPause = true;

	buttonAchivements = createButton(0.1f, 2.5f, 0.63f, 0.58f, 0.0005f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonAchivements->mText = L(STR_ACHIEVEMENTS);
	buttonAchivements->mEnabledOnPause = true;
	buttonAchivements->mClick = achivements_click;
	buttonAchivements->setIconTextureName("assets/gui/images/cup.png", 0.45, -0.02);
	buttonAchivements->mVerticalTextOffset = hofm * 0.15f;

	buttonLeaderboards = createButton(0.1f, 2.5f, 0.37f, 0.58f, 0.0005f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonLeaderboards->mText = L(STR_LEADERBOARDS);
	buttonLeaderboards->mEnabledOnPause = true;
	buttonLeaderboards->mClick = leaderboards_click;
	buttonLeaderboards->setIconTextureName("assets/gui/images/leaderboard.png", 0.5, -0.02);
	buttonLeaderboards->mVerticalTextOffset = hofm * 0.15f;

	float bcw = (0.09 * 0.75) / renderer::getInstance()->mRatio;
	buttonCloseGameService = createButton(0.09, 1.0, panelPopUpBack->mLeft + panelPopUpBack->mWidth - bcw * 0.5, panelPopUpBack->mTop + 0.08 * 0.75 * 0.5, 0.003, "assets/gui/images/close.png","assets/gui/images/close.png" );
	buttonCloseGameService->mEnabledOnPause = true;
	buttonCloseGameService->mClick = gameserviceesclose_click;

	
	float lineh = 1.0 / mHeight;
	float linew = 0.8;
	float lw = lineh / renderer::getInstance()->mRatio;

	imageLineGameService =  new image(panelPopUpBack->mLeft , panelPopUpBack->mTop + panelPopUpBack->mHeight * 0.35, panelPopUpBack->mWidth , lineh, 0.003);
	imageLineGameService->setTextureName(0, "assets/gui/images/line.png");
	engine::getInstance()->mGuiManager->addComponent(imageLineGameService);

	
	
	std::vector<std::string> lines;
	lines.push_back(L(STR_SEE_YOU_LATER));
	labelTellFriends = createLabel(mFont, 0.5, 0.37, lines);
	labelTellFriends->mEnabledOnPause = true;

	buttonTellFriends = createButton(0.1f, 2.1f, 0.5f, 0.6f, 0.0005f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonTellFriends->mText = L(STR_OK);
	buttonTellFriends->mEnabledOnPause = true;
	buttonTellFriends->mClick = installfreeno_click;

	panelDailyBonus = new panel(0.1f, 0.2f, 0.8f, 0.6f, 0.005f );
	panelDailyBonus->mEnabledOnPause = true;
	engine::getInstance()->mGuiManager->addComponent(panelDailyBonus);

	panelGift = new panel(0.25f, 0.2f, 0.5f, 0.6f, 0.005f );
	panelGift->mEnabledOnPause = true;
	engine::getInstance()->mGuiManager->addComponent(panelGift);

	buttonDailyBonus = createButton(0.125, 1.0, 0.1, 0.46, 0.08, "assets/gui/images/pbutton.png","assets/gui/images/pbuttond.png" );
#ifdef IS_IOS
	buttonDailyBonus->mLeft = bso + buttonDailyBonus->mWidth * 0.6;
#else
	buttonDailyBonus->mLeft = bso;
#endif
	buttonDailyBonus->resize(buttonDailyBonus->mLeft,buttonDailyBonus->mTop,buttonDailyBonus->mWidth,buttonDailyBonus->mHeight);
	buttonDailyBonus->setIconTextureName("assets/gui/images/dailybonus.png", 0.9, 0.0);
	buttonDailyBonus->mClick = dailybonus_click;


	buttonGift = createButton(0.125, 1.0, 0.1, 0.61, 0.08, "assets/gui/images/pbutton.png","assets/gui/images/pbuttond.png" );
#ifdef IS_IOS
	buttonGift->mLeft = bso + buttonGift->mWidth * 0.6;
#else
	buttonGift->mLeft = bso;
#endif
	buttonGift->resize(buttonGift->mLeft,buttonGift->mTop,buttonGift->mWidth,buttonGift->mHeight);
	buttonGift->setIconTextureName("assets/gui/images/gift.png", 0.6, 0.0);
	buttonGift->mClick = gif_click;


	buttonSaveLoad = createButton(0.125, 1.0, 0.1, 0.76, 0.08, "assets/gui/images/pbutton.png","assets/gui/images/pbuttond.png" );
#ifdef IS_IOS
	buttonSaveLoad->mLeft = bso + buttonSaveLoad->mWidth * 0.6;
#else
	buttonSaveLoad->mLeft = bso;
#endif
	buttonSaveLoad->resize(buttonSaveLoad->mLeft,buttonSaveLoad->mTop,buttonSaveLoad->mWidth,buttonSaveLoad->mHeight);
	buttonSaveLoad->setIconTextureName("assets/gui/images/saveload.png", 0.6, 0.0);
	buttonSaveLoad->mClick = saveload_click;



	

	buttonDailyBonusClose = createButton(0.09, 1.0, panelDailyBonus->mLeft + panelDailyBonus->mWidth - bcw * 0.5, panelDailyBonus->mTop + 0.08 * 0.75 * 0.5, 0.003, "assets/gui/images/close.png","assets/gui/images/close.png" );
	buttonDailyBonusClose->mEnabledOnPause = true;
	buttonDailyBonusClose->mClick = dailybonusclose_click;



	buttonGiftClose = createButton(0.09, 1.0, panelGift->mLeft + panelGift->mWidth - bcw * 0.5, panelGift->mTop + 0.08 * 0.75 * 0.5, 0.003, "assets/gui/images/close.png","assets/gui/images/close.png" );
	buttonGiftClose->mEnabledOnPause = true;
	buttonGiftClose->mClick = gifclose_click;

	
	panelSaveLoadBack = new panel(0.2f, 0.12f, 0.6f, 0.7f, 0.005f );
	panelSaveLoadBack->mEnabledOnPause = true;
	engine::getInstance()->mGuiManager->addComponent(panelSaveLoadBack);

	labelSavedGameHeader = createLabel(mFont, 0.25f, panelSaveLoadBack->mTop + panelSaveLoadBack->mHeight / 12.0f, L(STR_CLOUD_SAVED_GAMES));
	labelSavedGameHeader->mLeft = 0.22f;
	labelSavedGameHeader->mEnabledOnPause = true;

	float thw, thh;
	mFont->getTextSize(labelSavedGameHeader->mText, &thw, &thh);
	thw /= mWidth;
	float bsngw = 0.09 * 2.4 / renderer::getInstance()->mRatio;
	buttonSaveNewName = createButton(0.09, 2.4, labelSavedGameHeader->mLeft + thw + bsngw * 0.5, 
		panelSaveLoadBack->mTop + panelSaveLoadBack->mHeight / 12.0f, 0.003f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonSaveNewName->mText = L(STR_NEW_SAVE);
	buttonSaveNewName->mClick = savenewgame_click;
	buttonSaveNewName->mEnabledOnPause = true;

	buttonCloseSavedGames = createButton(0.09, 1.0, panelSaveLoadBack->mLeft + panelSaveLoadBack->mWidth - bcw * 0.5, panelSaveLoadBack->mTop + 0.08 * 0.75 * 0.5, 0.003, "assets/gui/images/close.png","assets/gui/images/close.png" );
	buttonCloseSavedGames->mEnabledOnPause = true;
	buttonCloseSavedGames->mClick = sgamesclose_click;

	for (int i = 0; i < MAX_SAVED_GAME; i++)
	{
		float parth = (panelSaveLoadBack->mHeight  / 6.0f);
		float hstart = panelSaveLoadBack->mTop + (i + 1) * parth;

		imageSaveLoadLines[i]  =  new image(panelSaveLoadBack->mLeft, hstart, panelSaveLoadBack->mWidth , lineh, 0.003);
		imageSaveLoadLines[i]->setTextureName(0, "assets/gui/images/line.png");
		imageSaveLoadLines[i]->mEnabledOnPause = true;
		engine::getInstance()->mGuiManager->addComponent(imageSaveLoadLines[i]);

		labelSavedDate[i] = createLabel(mSmallFont, 0.25f, hstart + parth * 0.5f, app->mProfile->mSavedGames[i].mSavedDate);
		labelSavedDate[i]->mLeft = 0.22f;
		labelSavedDate[i]->mEnabledOnPause = true;

		labelSavedName[i] = createLabel(mSmallFont, 0.6f, hstart + parth * 0.5f, app->mProfile->mSavedGames[i].mFileName);
		labelSavedName[i]->mLeft = 0.35f;
		labelSavedName[i]->mEnabledOnPause = true;
		
		float blw = 0.09 * 1.8 / renderer::getInstance()->mRatio; 
		buttonLoadSavedGame[i] = createButton(0.09, 1.8, panelSaveLoadBack->mLeft + panelSaveLoadBack->mWidth - 0.02 - blw * 0.5f, hstart + parth * 0.5f, 0.003f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
		buttonLoadSavedGame[i]->mText = L(STR_LOAD);
		if (i == 0)
			buttonLoadSavedGame[i]->mClick = load1_click;
		if (i == 1)
			buttonLoadSavedGame[i]->mClick = load2_click;
		if (i == 2)
			buttonLoadSavedGame[i]->mClick = load3_click;
		if (i == 3)
			buttonLoadSavedGame[i]->mClick = load4_click;
		if (i == 4)
			buttonLoadSavedGame[i]->mClick = load5_click;
		buttonLoadSavedGame[i]->mEnabledOnPause = true;
	}

	labelDailyBonus  = createLabel(mBiggerFont, 0.5, 0.26, L(STR_DAILY_BONUS));
	labelDailyBonus->mEnabledOnPause = true;



	imageDaliyBonusHeaderLine =  new image(0.1, 0.32f, linew , lineh, 0.003);
	imageDaliyBonusHeaderLine->setTextureName(0, "assets/gui/images/line.png");
	imageDaliyBonusHeaderLine->mEnabledOnPause = true;
	engine::getInstance()->mGuiManager->addComponent(imageDaliyBonusHeaderLine);

	
	for (int i = 0; i < 5; i++)
	{

		float sqrh = 0.32f;
		float partw = (panelDailyBonus->mWidth  / 5.0f);
		float wstart = panelDailyBonus->mLeft + i * partw;

		
		float sqrW = (0.36 * 0.58) / renderer::getInstance()->mRatio;
		
		imageSquareLines[i][0]  =  new image(wstart + (partw - sqrW) * 0.5, 0.39f, sqrW , lineh, 0.003);
		imageSquareLines[i][0]->setTextureName(0, "assets/gui/images/line.png");
		imageSquareLines[i][0]->mEnabledOnPause = true;
		engine::getInstance()->mGuiManager->addComponent(imageSquareLines[i][0]);

		imageSquareLines[i][1]  =  new image(wstart + (partw - sqrW) * 0.5, 0.39f + sqrh, sqrW , lineh, 0.003);
		imageSquareLines[i][1]->setTextureName(0, "assets/gui/images/line.png");
		imageSquareLines[i][1]->mEnabledOnPause = true;
		engine::getInstance()->mGuiManager->addComponent(imageSquareLines[i][1]);

		imageSquareLines[i][2]  =  new image(wstart + (partw - sqrW) * 0.5, 0.39f, lw , sqrh, 0.003);
		imageSquareLines[i][2]->setTextureName(0, "assets/gui/images/line.png");
		imageSquareLines[i][2]->mEnabledOnPause = true;
		engine::getInstance()->mGuiManager->addComponent(imageSquareLines[i][2]);

		imageSquareLines[i][3]  =  new image(wstart + (partw - sqrW) * 0.5 + sqrW, 0.39f, lw , sqrh, 0.003);
		imageSquareLines[i][3]->setTextureName(0, "assets/gui/images/line.png");
		imageSquareLines[i][3]->mEnabledOnPause = true;
		engine::getInstance()->mGuiManager->addComponent(imageSquareLines[i][3]);
		
		std::stringstream sday;
		sday << "Day ";
		sday << (i + 1);
		labelDays[i]  = createLabel(mFont, wstart + partw * 0.5f, 0.43, sday.str());
		labelDays[i]->mEnabledOnPause = true;

		std::stringstream sbonus;		
		sbonus << ((i + 1) * 10000);
		labelBonuses[i]  = createLabel(mFont, wstart + partw * 0.5f, 0.57, sbonus.str());
		labelBonuses[i]->mEnabledOnPause = true;
		labelBonuses[i]->setTextColor(1.0, 0.86, 0.54, 1.0);


		imageBonuses[i] = createImage(0.05, 1.0, wstart + partw * 0.5f,  0.52, 0.003f,  "assets/gui/images/gold.png");
		imageBonuses[i]->mEnabledOnPause = true;
		
		imageCheckedBonuses[i] = createImage(0.08, 1.0, wstart + partw * 0.5f,  0.66, 0.003f,  "assets/gui/images/check.png");
		imageCheckedBonuses[i]->mEnabledOnPause = true;
		
		labelTimeLeft[i]  = createLabel(mFont, wstart + partw * 0.5f, 0.66, "23:59:59");
		labelTimeLeft[i]->mEnabledOnPause = true;

		buttonCollectBonuses[i] = createButton(0.09, 1.8, wstart + partw * 0.5f, 0.655, 0.003f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
		buttonCollectBonuses[i]->mText = L(STR_COLLECT);
		if (i == 0)
			buttonCollectBonuses[i]->mClick = collect1_click;
		if (i == 1)
			buttonCollectBonuses[i]->mClick = collect2_click;
		if (i == 2)
			buttonCollectBonuses[i]->mClick = collect3_click;
		if (i == 3)
			buttonCollectBonuses[i]->mClick = collect4_click;
		if (i == 4)
			buttonCollectBonuses[i]->mClick = collect5_click;
		buttonCollectBonuses[i]->mEnabledOnPause = true;

	}
	

	for (int i = 0; i < 4; i++)
	{
		float parth = (panelGift->mHeight  / 4.0f);
		float hstart = panelGift->mTop + (i) * parth;

		if (i < 3)
		{
			imageGiftLines[i]  =  new image(panelGift->mLeft, hstart + parth, panelGift->mWidth , lineh, 0.003);
			imageGiftLines[i]->setTextureName(0, "assets/gui/images/line.png");
			imageGiftLines[i]->mEnabledOnPause = true;
			engine::getInstance()->mGuiManager->addComponent(imageGiftLines[i]);
		}

		float ciwo = 0.1 / renderer::getInstance()->mRatio;

		if (i == 0)
			imageCompanies[i] = createImage(0.1, 1.0, panelGift->mLeft + ciwo * 0.8,  hstart + parth * 0.5f, 0.003f,  "assets/gui/images/face.png");
		else if (i == 1)
			imageCompanies[i] = createImage(0.1, 1.0, panelGift->mLeft + ciwo * 0.8,  hstart + parth * 0.5f, 0.003f,  "assets/gui/images/twitter.png");
		else if (i == 2)
			imageCompanies[i] = createImage(0.1, 1.0, panelGift->mLeft + ciwo * 0.8,  hstart + parth * 0.5f, 0.003f,  "assets/gui/images/youtube.png");
		else if (i == 3)
			imageCompanies[i] = createImage(0.1, 1.0, panelGift->mLeft + ciwo * 0.8,  hstart + parth * 0.5f, 0.003f,  "assets/gui/images/watch.png");
		
		imageCompanies[i]->mEnabledOnPause = true;

		std::stringstream sbonus;	
		if (i < 3)
			sbonus << 25000;
		else
			sbonus << 5000;
		labelCompBonuses[i] = createLabel(mFont, imageCompanies[i]->mLeft + imageCompanies[i]->mWidth + ciwo , hstart + parth * 0.5f + 0.03, sbonus.str());
		labelCompBonuses[i]->mLeft = imageCompanies[i]->mLeft + imageCompanies[i]->mWidth + ciwo * 0.4;
		labelCompBonuses[i]->mEnabledOnPause = true;
		labelCompBonuses[i]->setTextColor(1.0, 0.86, 0.54, 1.0);

		if (i == 0)
		labelCompanies[i] = createLabel(mFont, imageCompanies[i]->mLeft + imageCompanies[i]->mWidth + ciwo , hstart + parth * 0.5f - 0.03, "Facebook");
		if (i == 1)
		labelCompanies[i] = createLabel(mFont, imageCompanies[i]->mLeft + imageCompanies[i]->mWidth + ciwo , hstart + parth * 0.5f - 0.03, "Twitter");
		if (i == 2)
		labelCompanies[i] = createLabel(mFont, imageCompanies[i]->mLeft + imageCompanies[i]->mWidth + ciwo , hstart + parth * 0.5f - 0.03, "Youtube");
		if (i == 3)
		labelCompanies[i] = createLabel(mFont, imageCompanies[i]->mLeft + imageCompanies[i]->mWidth + ciwo , hstart + parth * 0.5f - 0.03, "Ads Video");

		labelCompanies[i]->mLeft = imageCompanies[i]->mLeft + imageCompanies[i]->mWidth + ciwo * 0.4;
		labelCompanies[i]->mEnabledOnPause = true;
		

		float tw, th;
		mFont->getTextSize(labelCompBonuses[i]->mText, &tw, &th);
		tw /= mWidth;
		imageCompBonuses[i] = createImage(0.05, 1.0, imageCompanies[i]->mLeft + imageCompanies[i]->mWidth + ciwo ,  hstart + parth * 0.5f + 0.03, 0.003f,  "assets/gui/images/gold.png");
		imageCompBonuses[i]->mLeft = labelCompBonuses[i]->mLeft + tw + ciwo * 0.2;
		imageCompBonuses[i]->resize(imageCompBonuses[i]->mLeft,imageCompBonuses[i]->mTop,imageCompBonuses[i]->mWidth,imageCompBonuses[i]->mHeight);
	
		imageCompBonuses[i]->mEnabledOnPause = true;
		
		buttonCompBonuses[i] = createButton(0.09, 2.2, panelGift->mLeft + panelGift->mWidth - 0.1f, hstart + parth * 0.5f, 0.003f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttond.png", "assets/gui/images/pbuttond.png", true);
		buttonCompBonuses[i]->mLeft = panelGift->mLeft + panelGift->mWidth - 0.09 * 2.2 / renderer::getInstance()->mRatio - ciwo * 1.0;
		buttonCompBonuses[i]->resize(buttonCompBonuses[i]->mLeft,buttonCompBonuses[i]->mTop,buttonCompBonuses[i]->mWidth,buttonCompBonuses[i]->mHeight);
	
		buttonCompBonuses[i]->mEnabledOnPause = true;
		if (i == 0)
		{
			buttonCompBonuses[i]->mText = L(STR_LIKE);
			buttonCompBonuses[i]->setColor(vec4(0.02,1.43,2.70,1));
			buttonCompBonuses[i]->mClick = facelike_click;
		}
		if (i == 1)
		{
			buttonCompBonuses[i]->mText = L(STR_FOLLOW);
			buttonCompBonuses[i]->setColor(vec4(1.69,3.45,4.27,1));
			buttonCompBonuses[i]->mClick = twitterfollow_click;
		}
		if (i == 2)
		{
			buttonCompBonuses[i]->mText = L(STR_SUBSCRIBE);
			buttonCompBonuses[i]->setColor(vec4(3.45,0.84,0.74,1));
			buttonCompBonuses[i]->mClick = youtubesubs_click;
		}
		if (i == 3)
		{
			buttonCompBonuses[i]->mText = L(STR_WATCH);
			buttonCompBonuses[i]->setColor(vec4(1.38,2.76, 0.0,1));
			buttonCompBonuses[i]->mClick = watchvideo_click;
		}

		imageCheckedCompBonuses[i] = createImage(0.08, 1.0, buttonCompBonuses[i]->mLeft + buttonCompBonuses[i]->mWidth * 0.5f, hstart + parth * 0.5f, 0.003f,  "assets/gui/images/check.png");
		imageCheckedCompBonuses[i]->mEnabledOnPause = true;
	

	}

	float sor = 0.075 / renderer::getInstance()->mRatio;
	buttonSoundOn = createButton(0.15, 1.0, 1.0 - sor , 0.16, 0.08f,  "assets/gui/images/soundoff.png", "assets/gui/images/soundoffdown.png");
	buttonSoundOn->mClick = soundon_click;

	buttonSoundOff = createButton(0.15, 1.0, 1.0 - sor , 0.16, 0.08f,  "assets/gui/images/soundon.png", "assets/gui/images/soundondown.png");
	buttonSoundOff->mClick = soundoff_click;

    float eor = 0.1525 / renderer::getInstance()->mRatio;
    buttonExternalAds = createButton(0.25, 1.0, 1.0 - eor , 0.7, 0.08f,  "assets/gui/images/sofascore.png", "assets/gui/images/sofascoredown.png");
    buttonExternalAds->mClick = externalads_click;

	disable();
}

void mainMenu::onLanguageChanged()
{	


}

void mainMenu::enableDailyBonusIfAvailable()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	buttonDailyBonus->mVisible = true;

	// yada
	for (int i = 0; i < 5; i++)
	{	
		if (app->mProfile->mRewardedDays[i] == 0)
			buttonDailyBonus->mVisible = true;
	}
	
}


void mainMenu::enable()
{
	if (!mEnabled)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

		mEnabled = true;
		
		buttonMoreApps->mVisible = true;

		enableDailyBonusIfAvailable();

        //buttonExternalAds->mVisible = true;
		buttonPlay->mVisible = true;		
		buttonHighScores->mVisible = true;
		buttonBestGoals->mVisible = true;	
		buttonPlayerProfile->mVisible = true;	
		imageBottomBack->mVisible = true;	
		imageTopBack->mVisible = true;
#ifdef IS_IOS
        buttonBack->mVisible = false;
#else
        buttonBack->mVisible = true;
#endif
		buttonPurchase->mVisible = true;
		labelGold->mVisible = true;	
		imageGold->mVisible = true;	

		
		buttonGift->mVisible = true;
		buttonSaveLoad->mVisible = true;
		
		if (app->mProfile->mSound == 0)
		{
			buttonSoundOn->mVisible = true;	
			buttonSoundOff->mVisible = false;
		}
		else
		{
			buttonSoundOff->mVisible = true;
			buttonSoundOn->mVisible = false;	
		}

#ifndef IS_IOS


		if (app->mSignedIn == 0)
		{
			buttonSignIn->mVisible = true;
		}
		else
		{
			buttonSignOut->mVisible = true;
		}
#endif

		if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu)) != NULL)
		{
			if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->mOnlineInvites > 0)
				if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites != NULL)
				dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites->mVisible = true;
		}

	}
}

void mainMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;

        buttonExternalAds->mVisible = false;
		buttonMoreApps->mVisible = false;
		
		buttonPlay->mVisible = false;
		
		buttonHighScores->mVisible = false;	
		buttonBestGoals->mVisible = false;	
		buttonPlayerProfile->mVisible = false;	
		imageBottomBack->mVisible = false;	
		imageTopBack->mVisible = false;	
		
		buttonBack->mVisible = false;	
		buttonPurchase->mVisible = false;	

		labelGold->mVisible = false;	
		imageGold->mVisible = false;	
		

		buttonSignIn->mVisible = false;
		buttonSignOut->mVisible = false;

		panelPopUpBack->mVisible = false;
		exitInfo->mVisible = false;
		buttonYes->mVisible = false;
		buttonNo->mVisible = false;

        connectInfo->mVisible = false;
        buttonConnectInfoOk->mVisible = false;
        
		rateInfo->mVisible = false;
		buttonRateYes->mVisible = false;
		buttonRateNo->mVisible = false;

		gameServiceInfo->mVisible = false;
		buttonAchivements->mVisible = false;
		buttonLeaderboards->mVisible = false;
		buttonCloseGameService->mVisible = false;
		imageLineGameService->mVisible = false;

		buttonSoundOn->mVisible = false;
		buttonSoundOff->mVisible = false;

		buttonTellFriends->mVisible = false;
		labelTellFriends->mVisible = false;
		buttonDailyBonus->mVisible = false;
		buttonGift->mVisible = false;
		buttonSaveLoad->mVisible = false;

		panelDailyBonus->mVisible = false;
		buttonDailyBonusClose->mVisible = false;
		labelDailyBonus->mVisible = false;
		imageDaliyBonusHeaderLine->mVisible = false;
		
		for (int i = 0; i < 5; i++)
		{
			for (int j = 0; j < 4; j++)		
				imageSquareLines[i][j]->mVisible = false;

			labelDays[i]->mVisible = false;
			labelBonuses[i]->mVisible = false;
			imageBonuses[i]->mVisible = false;
			labelTimeLeft[i]->mVisible = false;
			buttonCollectBonuses[i]->mVisible = false;
			imageCheckedBonuses[i]->mVisible = false;

		}
	
		panelGift->mVisible = false;
		buttonGiftClose->mVisible = false;

		for (int i = 0; i < 4; i++)
		{		
			if (i < 3)
			{
				imageGiftLines[i]->mVisible = false;
			}

			imageCompanies[i]->mVisible = false;
			imageCompBonuses[i]->mVisible = false;
			labelCompBonuses[i]->mVisible = false;
			buttonCompBonuses[i]->mVisible = false;
			labelCompanies[i]->mVisible = false;
			imageCheckedCompBonuses[i]->mVisible = false;
			
		}

		panelSaveLoadBack->mVisible = false;
		buttonCloseSavedGames->mVisible = false;
		labelSavedGameHeader->mVisible = false;
		buttonSaveNewName->mVisible = false;
	

		for (int i = 0; i < MAX_SAVED_GAME; i++)
		{
			imageSaveLoadLines[i]->mVisible = false;
			labelSavedDate[i]->mVisible = false;
			labelSavedName[i]->mVisible = false;
			buttonLoadSavedGame[i]->mVisible = false;
		}

	}
}

void mainMenu::back()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	if (!app->mGamePaused)
	askForExit();
}



