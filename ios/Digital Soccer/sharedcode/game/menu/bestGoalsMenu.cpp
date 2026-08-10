
#include "bestGoalsMenu.h"
#include "../footballCraftApp.h"
#include "../../msA/Util/profileRepository.h"
#include "../../msA/Util/flags.h"
#include "../../msA/Util/stringUtil.h"
#include <sstream>


void untabbestgoalssubcomponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	men->panelBack->mVisible = false;
	men->scrollBarPanelBack->mVisible = false;
	men->labelListHeader->mVisible = false;
	

	for (int i = 0; i < MAX_REPLAY_COUNT; i++)
	{
		
		men->labelOrder[i]->mVisible = false;
		men->imageCountry[i]->mVisible = false;
		men->labelNickName[i]->mVisible = false;
		men->labelScore[i]->mVisible = false;
		men->buttonWatch[i]->mVisible = false;
		men->imageLine[i]->mVisible = false;
		men->buttonShare[i]->mVisible = false;
		
		
	}
	men->imageLine[MAX_REPLAY_COUNT]->mVisible = false;
	
}

void showplayerreplay(int index)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
		
	app->mReplayType = footballCraftApp::PlayerReplay;
	app->mReplayIndex = index;

	app->mLoadType = footballCraftApp::ReplayLoading;
	app->mGameStatus = footballCraftApp::LoadingStatus;
	
	engine::getInstance()->renderCountOfInitialImage = 0;

	app->disableMenu();

}

void showworldreplay(int index)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mReplayType = footballCraftApp::WorldReplay;
	app->mReplayIndex = index;

	app->mLoadType = footballCraftApp::ReplayLoading;
	app->mGameStatus = footballCraftApp::LoadingStatus;
	
	engine::getInstance()->renderCountOfInitialImage = 0;

	app->disableMenu();

}

void showtodaysreplay(int index)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mReplayType = footballCraftApp::TodaysReplay;
	app->mReplayIndex = index;

	app->mLoadType = footballCraftApp::ReplayLoading;
	app->mGameStatus = footballCraftApp::LoadingStatus;
	
	engine::getInstance()->renderCountOfInitialImage = 0;

	app->disableMenu();
}


void sharereplay0_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 0;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay1_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 1;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay2_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 2;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay3_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 3;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay4_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 4;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay5_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 5;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay6_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 6;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay7_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 7;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay8_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 8;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void sharereplay9_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	int pi = 9;
	if (men->buttonShare[pi]->mColor[3] > 0.15)
	{
		app->mSnapShotReplay = 1;
		showplayerreplay(pi);
	}
}

void showreplay0_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[0]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(0);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(0);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(0);
		}


	}



}

void showreplay1_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[1]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(1);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(1);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(1);
		}
	}
	
}

void showreplay2_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[2]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(2);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(2);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(2);
		}
	}
}	

void showreplay3_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[3]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(3);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(3);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(3);
		}
	}
}	


void showreplay4_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[4]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(4);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(4);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(4);
		}
	}
}	

void showreplay5_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[5]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(5);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(5);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(5);
		}
	}
}

void showreplay6_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[6]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(6);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(6);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(6);
		}
	}
}

void showreplay7_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[7]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(7);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(7);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(7);
		}
	}
}

void showreplay8_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[8]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(8);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(8);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(8);
		}
	}
}

void showreplay9_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[9]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(9);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(9);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(9);
		}
	}
}

void showreplay10_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[10]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(10);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(10);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(10);
		}
	}
}

void showreplay11_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[11]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(11);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(11);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(11);
		}
	}
}

void showreplay12_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[12]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(12);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(12);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(12);
		}
	}
}

void showreplay13_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[13]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(13);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(13);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(13);
		}
	}
}

void showreplay14_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[14]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(14);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(14);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(14);
		}
	}
}

void showreplay15_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[15]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(15);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(15);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(15);
		}
	}
}

void showreplay16_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[16]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(16);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(16);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(16);
		}
	}
}

void showreplay17_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[17]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(17);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(17);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(17);
		}
	}
}

void showreplay18_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[18]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(18);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(18);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(18);
		}
	}
}

void showreplay19_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[19]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(19);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(19);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(19);
		}
	}
}

void showreplay20_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[20]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(20);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(20);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(20);
		}
	}
}

void showreplay21_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[21]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(21);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(21);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(21);
		}
	}
}

void showreplay22_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[22]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(22);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(22);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(22);
		}
	}
}

void showreplay23_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[23]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(23);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(23);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(23);
		}
	}
}

void showreplay24_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[24]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(24);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(24);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(24);
		}
	}
}

void showreplay25_click(float x, float y, float u, float v)
{
	int index = 25;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay26_click(float x, float y, float u, float v)
{
	int index = 26;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay27_click(float x, float y, float u, float v)
{
	int index = 27;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay28_click(float x, float y, float u, float v)
{
	int index = 28;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay29_click(float x, float y, float u, float v)
{
	int index = 29;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay30_click(float x, float y, float u, float v)
{
	int index = 30;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay31_click(float x, float y, float u, float v)
{
	int index = 31;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay32_click(float x, float y, float u, float v)
{
	int index = 32;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay33_click(float x, float y, float u, float v)
{
	int index = 33;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay34_click(float x, float y, float u, float v)
{
	int index = 34;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay35_click(float x, float y, float u, float v)
{
	int index = 35;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay36_click(float x, float y, float u, float v)
{
	int index = 36;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay37_click(float x, float y, float u, float v)
{
	int index = 37;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay38_click(float x, float y, float u, float v)
{
	int index = 38;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay39_click(float x, float y, float u, float v)
{
	int index = 39;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay40_click(float x, float y, float u, float v)
{
	int index = 40;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay41_click(float x, float y, float u, float v)
{
	int index = 41;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay42_click(float x, float y, float u, float v)
{
	int index = 42;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay43_click(float x, float y, float u, float v)
{
	int index = 43;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay44_click(float x, float y, float u, float v)
{
	int index = 44;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay45_click(float x, float y, float u, float v)
{
	int index = 45;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay46_click(float x, float y, float u, float v)
{
	int index = 46;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay47_click(float x, float y, float u, float v)
{
	int index = 47;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay48_click(float x, float y, float u, float v)
{
	int index = 48;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}

void showreplay49_click(float x, float y, float u, float v)
{
	int index = 49;

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (men->buttonWatch[index]->mColor[3] > 0.15)
	{
		if (men->buttonPlayer->mTapped)
		{
			showplayerreplay(index);
		}
		else if (men->buttonWorld->mTapped)
		{
			showworldreplay(index);
		}
		else if (men->buttonTodays->mTapped)
		{
			showtodaysreplay(index);
		}
	}
}
void bestgoalsmenuback_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mProfile->saveProfile();

	app->mGui->setMenu(gui::MainMenu);

}

void cullcomponent(baseComponent* comp, float baseh)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	float hepsilon = 0.08f;
	if (baseh < men->panelBack->mTop)
	{
		comp->mTextColor[3] = 0.0f;
		comp->mColor[3] = 0.0f;
		return;
	}

	if (baseh + hepsilon > men->panelBack->mTop + men->panelBack->mHeight)
	{
		comp->mTextColor[3] = 0.0f;
		comp->mColor[3] = 0.0f;
		return;
	}

	if (baseh - hepsilon < men->panelBack->mTop)
	{
		comp->mTextColor[3] = ( baseh - men->panelBack->mTop) / hepsilon;
		comp->mColor[3] = ( baseh - men->panelBack->mTop) / hepsilon;
		return;
	}

	if (baseh + 2.0f *  hepsilon > men->panelBack->mTop + men->panelBack->mHeight)
	{
		comp->mTextColor[3] = ( men->panelBack->mTop + men->panelBack->mHeight - (baseh + hepsilon) ) / hepsilon;
		comp->mColor[3] = ( men->panelBack->mTop + men->panelBack->mHeight - (baseh + hepsilon) ) / hepsilon;
		return;
	}
	
	comp->mTextColor[3] = 1.0;
	comp->mColor[3] = 1.0;
}

void refreshScrolledComponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));


	float lineoffset = 0.12f;
	if (men->buttonWorld->mTapped)
	{
		float offset = men->scrollBarPanelBack->mCurrentValue * 5.44f;

		men->labelListHeader->mTop = 0.2f - offset;
		cullcomponent(men->labelListHeader,  0.22f - offset);

		for (int i = 0; i < WORLD_REPLAY_COUNT; i++)
		{
		
			men->labelOrder[i]->mTop = 0.32 + lineoffset * (float)i - offset;

			men->imageCountry[i]->mTop = 0.32 + lineoffset * (float)i - offset;
			men->imageCountry[i]->resize(men->imageCountry[i]->mLeft, men->imageCountry[i]->mTop, men->imageCountry[i]->mWidth, men->imageCountry[i]->mHeight);
		
			men->labelNickName[i]->mTop = 0.32 + lineoffset * (float)i - offset;

			men->labelScore[i]->mTop = 0.32 + lineoffset * (float)i - offset;
			men->labelScore[i]->mLeft = 0.53f;

			men->buttonWatch[i]->mTop = 0.3 + lineoffset * (float)i - offset;
			men->buttonWatch[i]->mLeft = 0.65f;
			men->buttonWatch[i]->resize(men->buttonWatch[i]->mLeft, men->buttonWatch[i]->mTop, men->buttonWatch[i]->mWidth, men->buttonWatch[i]->mHeight);
			men->buttonWatch[i]->refreshIconVertices();
	
			men->imageLine[i]->mTop = 0.2775 + lineoffset * (float)i - offset;
			men->imageLine[i]->mWidth = 0.6f;
			men->imageLine[i]->resize(men->imageLine[i]->mLeft, men->imageLine[i]->mTop, men->imageLine[i]->mWidth, men->imageLine[i]->mHeight);
	


			cullcomponent(men->labelOrder[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->imageCountry[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->labelNickName[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->labelScore[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->buttonWatch[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->imageLine[i], 0.2775 + lineoffset * (float)i - offset);

		}
		men->imageLine[WORLD_REPLAY_COUNT]->mTop = 0.2775 + lineoffset * (float)WORLD_REPLAY_COUNT - offset;
		men->imageLine[WORLD_REPLAY_COUNT]->mWidth = 0.6f;
		men->imageLine[WORLD_REPLAY_COUNT]->resize(men->imageLine[WORLD_REPLAY_COUNT]->mLeft, men->imageLine[WORLD_REPLAY_COUNT]->mTop, men->imageLine[WORLD_REPLAY_COUNT]->mWidth, men->imageLine[WORLD_REPLAY_COUNT]->mHeight);
		cullcomponent(men->imageLine[WORLD_REPLAY_COUNT], 0.23 + lineoffset * (float)WORLD_REPLAY_COUNT - offset);
	}
	else if (men->buttonTodays->mTapped)
	{
		float offset = men->scrollBarPanelBack->mCurrentValue * 0.0f;

		men->labelListHeader->mTop = 0.2f - offset;
		cullcomponent(men->labelListHeader,  0.22f - offset);

		for (int i = 0; i < TODAYS_REPLAY_COUNT; i++)
		{
		
			men->labelOrder[i]->mTop = 0.32 + lineoffset * (float)i - offset;

			men->imageCountry[i]->mTop = 0.32 + lineoffset * (float)i - offset;
			men->imageCountry[i]->resize(men->imageCountry[i]->mLeft, men->imageCountry[i]->mTop, men->imageCountry[i]->mWidth, men->imageCountry[i]->mHeight);
		
			men->labelNickName[i]->mTop = 0.32 + lineoffset * (float)i - offset;

			men->labelScore[i]->mTop = 0.32 + lineoffset * (float)i - offset;
			men->labelScore[i]->mLeft = 0.53f;

			men->buttonWatch[i]->mLeft = 0.65f;
			men->buttonWatch[i]->mTop = 0.3 + lineoffset * (float)i - offset;
			men->buttonWatch[i]->resize(men->buttonWatch[i]->mLeft, men->buttonWatch[i]->mTop, men->buttonWatch[i]->mWidth, men->buttonWatch[i]->mHeight);
			men->buttonWatch[i]->refreshIconVertices();
	
			men->imageLine[i]->mTop = 0.2775 + lineoffset * (float)i - offset;
			men->imageLine[i]->mWidth = 0.6f;
			men->imageLine[i]->resize(men->imageLine[i]->mLeft, men->imageLine[i]->mTop, men->imageLine[i]->mWidth, men->imageLine[i]->mHeight);
	


			cullcomponent(men->labelOrder[i], 0.3 + lineoffset* (float)i - offset);
			cullcomponent(men->imageCountry[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->labelNickName[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->labelScore[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->buttonWatch[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->imageLine[i], 0.2775 + lineoffset * (float)i - offset);

		}
		men->imageLine[TODAYS_REPLAY_COUNT]->mTop = 0.2775 + lineoffset * (float)TODAYS_REPLAY_COUNT - offset;
		men->imageLine[TODAYS_REPLAY_COUNT]->mWidth = 0.6f;
		men->imageLine[TODAYS_REPLAY_COUNT]->resize(men->imageLine[TODAYS_REPLAY_COUNT]->mLeft, men->imageLine[TODAYS_REPLAY_COUNT]->mTop, men->imageLine[TODAYS_REPLAY_COUNT]->mWidth, men->imageLine[TODAYS_REPLAY_COUNT]->mHeight);
		cullcomponent(men->imageLine[TODAYS_REPLAY_COUNT], 0.23 + 0.1 * (float)TODAYS_REPLAY_COUNT - offset);
	}
	else if (men->buttonPlayer->mTapped)
	{
		float offset = men->scrollBarPanelBack->mCurrentValue * 0.64f;

		men->labelListHeader->mTop = 0.2f - offset;
		cullcomponent(men->labelListHeader,  0.22f - offset);

		for (int i = 0; i < PLAYER_REPLAY_COUNT; i++)
		{
		
			men->labelOrder[i]->mTop = 0.32 + lineoffset * (float)i - offset;

			men->labelScore[i]->mTop = 0.32 + lineoffset * (float)i - offset;
			men->labelScore[i]->mLeft = 0.27f;

			men->buttonWatch[i]->mLeft = 0.4f;
			men->buttonWatch[i]->mTop = 0.3 + lineoffset * (float)i - offset;
			men->buttonWatch[i]->resize(men->buttonWatch[i]->mLeft, men->buttonWatch[i]->mTop, men->buttonWatch[i]->mWidth, men->buttonWatch[i]->mHeight);
			men->buttonWatch[i]->refreshIconVertices();
	

			men->buttonShare[i]->mLeft = 0.56f;
			men->buttonShare[i]->mTop = 0.3 + lineoffset * (float)i - offset;
			men->buttonShare[i]->resize(men->buttonShare[i]->mLeft, men->buttonShare[i]->mTop, men->buttonShare[i]->mWidth, men->buttonShare[i]->mHeight);
			men->buttonShare[i]->refreshIconVertices();

			men->imageLine[i]->mTop = 0.2775 + lineoffset * (float)i - offset;
			men->imageLine[i]->mWidth = 0.5f;
			men->imageLine[i]->resize(men->imageLine[i]->mLeft, men->imageLine[i]->mTop, men->imageLine[i]->mWidth, men->imageLine[i]->mHeight);
	


			cullcomponent(men->labelOrder[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->labelScore[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->buttonWatch[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->buttonShare[i], 0.3 + lineoffset * (float)i - offset);
			cullcomponent(men->imageLine[i], 0.2775 + lineoffset * (float)i - offset);

		}
		men->imageLine[PLAYER_REPLAY_COUNT]->mTop = 0.2775 + lineoffset * (float)PLAYER_REPLAY_COUNT - offset;
		men->imageLine[PLAYER_REPLAY_COUNT]->mWidth = 0.5f;
		men->imageLine[PLAYER_REPLAY_COUNT]->resize(men->imageLine[PLAYER_REPLAY_COUNT]->mLeft, men->imageLine[PLAYER_REPLAY_COUNT]->mTop, men->imageLine[PLAYER_REPLAY_COUNT]->mWidth, men->imageLine[PLAYER_REPLAY_COUNT]->mHeight);
		cullcomponent(men->imageLine[PLAYER_REPLAY_COUNT], 0.23 + 0.1 * (float)PLAYER_REPLAY_COUNT - offset);
	}
}

void scrollbar_down(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	if (v <= 0.08)
		men->scrollBarPanelBack->mCurrentValue = 0.0f;
	else if (v >= 0.92)
		men->scrollBarPanelBack->mCurrentValue = 1.0f;
	else
		men->scrollBarPanelBack->mCurrentValue = (v - 0.08f) / 0.84f;
	
	
	if (men->scrollBarPanelBack->mCurrentValue > 1.0)
		men->scrollBarPanelBack->mCurrentValue = 1.0;
	if (men->scrollBarPanelBack->mCurrentValue < 0.0)
		men->scrollBarPanelBack->mCurrentValue = 0.0;

	refreshScrolledComponents();
}

void scrollbar_move(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));

	men->scrollBarPanelBack->mCurrentValue +=  ((y / men->mHeight) / (men->scrollBarPanelBack->mHeight - 0.09 - 0.03));
	if (men->scrollBarPanelBack->mCurrentValue > 1.0)
		men->scrollBarPanelBack->mCurrentValue = 1.0;
	if (men->scrollBarPanelBack->mCurrentValue < 0.0)
		men->scrollBarPanelBack->mCurrentValue = 0.0;

	refreshScrolledComponents();
}

void world_tapped(float x, float y, float u, float v, bool playSound)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabbestgoalssubcomponents();
	
	men->buttonWorld->mTapped = true;
	men->buttonTodays->mTapped = false;
	men->buttonPlayer->mTapped = false;

	men->panelBack->mVisible = true;
	men->scrollBarPanelBack->mVisible = true;
	men->labelListHeader->mVisible = true;
	men->labelListHeader->mText = "WORLD BEST GOALS";

	int maxreplays  = WORLD_REPLAY_COUNT;

	for (int i = 0; i < WORLD_REPLAY_COUNT; i++)
	{
		if (app->mProfile->mWorldBestGoals[i].mScore <= 0)
		{
			maxreplays = i;
			break;
		}
	}

	for (int i = 0; i < maxreplays; i++)
	{
		
		men->labelOrder[i]->mVisible = true;
		men->imageCountry[i]->mVisible = true;
		men->labelNickName[i]->mVisible = true;
		men->labelScore[i]->mVisible = true;
		men->buttonWatch[i]->mVisible = true;
		men->imageLine[i]->mVisible = true;

		std::stringstream sscore;
		sscore << app->mProfile->mWorldBestGoals[i].mScore;
		men->labelScore[i]->mText = sscore.str();

		std::string s = ToStdString(app->mProfile->mWorldBestGoals[i].mNickName);
		men->labelNickName[i]->mText = s;

		std::stringstream texturePath;
		texturePath << "assets/flagtextures/";
		texturePath << app->mProfile->mWorldBestGoals[i].mCountry;
		texturePath << ".bmp";

		std::string currenttexturePath = men->imageCountry[i]->getTextureName(0);
		if (currenttexturePath.compare(texturePath.str()) != 0)
		{
			texture* text = fileManager::loadTexture(texturePath.str().c_str(), false);
			men->imageCountry[i]->setTextureName(0, texturePath.str());
			men->imageCountry[i]->setTexture(0, text);
		}

	}
	men->imageLine[maxreplays]->mVisible = true;
	
	men->scrollBarPanelBack->mCurrentValue = 0.0f;
	refreshScrolledComponents();
}

void wor_tapped(float x, float y, float u, float v)
{
	world_tapped(x, y, u, v,true);
}

void todays_tapped(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));
	engine::getInstance()->mSoundManager->playSound(0);

	untabbestgoalssubcomponents();

	men->buttonWorld->mTapped = false;
	men->buttonTodays->mTapped = true;
	men->buttonPlayer->mTapped = false;
	
	men->panelBack->mVisible = true;
	men->labelListHeader->mVisible = true;
	men->labelListHeader->mText = "TODAY'S BEST GOALS";



	int maxreplays  = TODAYS_REPLAY_COUNT;

	for (int i = 0; i < TODAYS_REPLAY_COUNT; i++)
	{
		if (app->mProfile->mTodaysBestGoals[i].mScore <= 0)
		{
			maxreplays = i;
			break;
		}
	}

	for (int i = 0; i < maxreplays; i++)
	{
		
		men->labelOrder[i]->mVisible = true;
		men->imageCountry[i]->mVisible = true;
		men->labelNickName[i]->mVisible = true;
		men->labelScore[i]->mVisible = true;
		men->buttonWatch[i]->mVisible = true;
		men->imageLine[i]->mVisible = true;

		std::stringstream sscore;
		sscore << app->mProfile->mTodaysBestGoals[i].mScore;
		men->labelScore[i]->mText = sscore.str();

		std::string s = ToStdString(app->mProfile->mTodaysBestGoals[i].mNickName);
		men->labelNickName[i]->mText = s;

		std::stringstream texturePath;
		texturePath << "assets/flagtextures/";
		texturePath << app->mProfile->mTodaysBestGoals[i].mCountry;
		texturePath << ".bmp";

		std::string currenttexturePath = men->imageCountry[i]->getTextureName(0);
		if (currenttexturePath.compare(texturePath.str()) != 0)
		{
			texture* text = fileManager::loadTexture(texturePath.str().c_str(), false);
			men->imageCountry[i]->setTextureName(0, texturePath.str());
			men->imageCountry[i]->setTexture(0, text);
		}

	}
	men->imageLine[maxreplays]->mVisible = true;
	
	men->scrollBarPanelBack->mCurrentValue = 0.0f;
	refreshScrolledComponents();
}

void player_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	bestGoalsMenu* men = dynamic_cast<bestGoalsMenu*>(app->mGui->getMenu(gui::BestGoalsMenu));
	engine::getInstance()->mSoundManager->playSound(0);

	untabbestgoalssubcomponents();

	men->buttonWorld->mTapped = false;
	men->buttonTodays->mTapped = false;
	men->buttonPlayer->mTapped = true;	

	men->panelBack->mVisible = true;
	men->labelListHeader->mVisible = true;
	men->scrollBarPanelBack->mVisible = true;
	men->labelListHeader->mText = "YOUR BEST GOALS";

	int maxreplays  = PLAYER_REPLAY_COUNT;

	for (int i = 0; i < PLAYER_REPLAY_COUNT; i++)
	{
		if (app->mProfile->mBestGoals[i].mScore <= 0)
		{
			maxreplays = i;
			break;
		}
	}
	

	for (int i = 0; i < maxreplays; i++)
	{
		
		men->labelOrder[i]->mVisible = true;
		men->labelScore[i]->mVisible = true;
		men->buttonWatch[i]->mVisible = true;
		men->imageLine[i]->mVisible = true;
		men->buttonShare[i]->mVisible = true;

		std::stringstream sscore;
		sscore << app->mProfile->mBestGoals[i].mScore;
		men->labelScore[i]->mText = sscore.str();

	}
	men->imageLine[maxreplays]->mVisible = true;
	
	men->scrollBarPanelBack->mCurrentValue = 0.0f;
	refreshScrolledComponents();

}

bestGoalsMenu::bestGoalsMenu(int w, int h):
	baseMenu(w, h)
{

}

void bestGoalsMenu::createComponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	float h = 0.5f;
	float w = ((h * (float)mHeight) * 1.0f) / (float)mWidth;

	float pHei = 0.09f;
	float wid = (pHei / renderer::getInstance()->mRatio ) * 1.5f ;
	buttonBack = createButton(pHei, 1.5f, wid * 0.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonBack->setIconTextureName("assets/gui/images/back.png", 0.8, 0.0);
	buttonBack->mClick = bestgoalsmenuback_click;

	float categoryaspect = 1.8f;
	float wid2 = ((pHei - 0.005) / renderer::getInstance()->mRatio ) * categoryaspect ;


	panelBack = new panel(0.1f, 0.145f, 0.8f , 0.805f, 0.1);
	engine::getInstance()->mGuiManager->addComponent(panelBack);
	
	float sw = 0.09f / renderer::getInstance()->mRatio;
	scrollBarPanelBack = new verticalScrollBar(sw, panelBack);
	engine::getInstance()->mGuiManager->addComponent(scrollBarPanelBack);
	
	scrollBarPanelBack->mTouchMove = scrollbar_move;
	scrollBarPanelBack->mTouchDown = scrollbar_down;

	buttonWorld = createTapButton(pHei - 0.005, categoryaspect, 0.5 - wid2 * 1.0f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
	buttonWorld->setIconTextureName("assets/gui/images/world.png", 0.7, 0.0);
	buttonWorld->mTouchDown = wor_tapped;

	buttonTodays = createTapButton(pHei - 0.005, categoryaspect, 0.5 - wid2 * 0.0f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
	buttonTodays->setIconTextureName("assets/gui/images/calendar.png", 0.7, 0.0);
	buttonTodays->mTouchDown = todays_tapped;

	buttonPlayer = createTapButton(pHei - 0.005, categoryaspect, 0.5 + wid2 * 1.0f , pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
	buttonPlayer->setIconTextureName("assets/gui/images/head.png", 0.85, 0.0);
	buttonPlayer->mTouchDown = player_tapped;


	labelListHeader =  new label(0.17f, 0.2, "WORLD BEST GOALS");
	labelListHeader->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelListHeader->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelListHeader);


	float lineoffset = 0.12f;

	for (int i = 0; i < MAX_REPLAY_COUNT; i++)
	{
		std::stringstream sorder;
		sorder << (i + 1);
		labelOrder[i] =  new label(0.17f, 0.32f + lineoffset * (float)i, sorder.str());
		labelOrder[i]->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
		labelOrder[i]->mFont = mFont;
		engine::getInstance()->mGuiManager->addComponent(labelOrder[i]);

		float imageh = 0.04;
		float imagew = 0.06 / renderer::getInstance()->mRatio;

		imageCountry[i] =  new image(0.25, 0.32f + lineoffset * (float)i, imagew , imageh, 0.06);
		imageCountry[i]->setTextureName(0, "assets/flagtextures/UK.bmp");
		imageCountry[i]->mColored = true;
		imageCountry[i]->setColor(vec4(1,1,1,1));
		engine::getInstance()->mGuiManager->addComponent(imageCountry[i]);

		labelNickName[i] =  new label(0.35f, 0.32f + lineoffset * (float)i, "Sergeras");
		labelNickName[i]->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
		labelNickName[i]->mFont = mFont;
		engine::getInstance()->mGuiManager->addComponent(labelNickName[i]);

		labelScore[i] =  new label(0.53f, 0.32f + lineoffset * (float)i, "1986");
		labelScore[i]->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
		labelScore[i]->mFont = mFont;
		engine::getInstance()->mGuiManager->addComponent(labelScore[i]);

		float buttonh = 0.08;
		float buttonw = 0.12 / renderer::getInstance()->mRatio;

		buttonWatch[i] =  new button(0.65, 0.3f + lineoffset * (float)i, buttonw , buttonh, 0.06, "");
		buttonWatch[i]->setTextureName(0, "assets/gui/images/gbutton.png");
		buttonWatch[i]->setDownTextureName("assets/gui/images/gbuttondown.png");
		buttonWatch[i]->setIconTextureName("assets/gui/images/play.png", 0.55, -0.0);
		buttonWatch[i]->mColored = true;
		buttonWatch[i]->setTextColor(1, 1, 1, 1);
		buttonWatch[i]->setColor(vec4(1, 1, 1, 1));
		buttonWatch[i]->mFont = mFont;
		buttonWatch[i]->mVerticalTextOffset = -0.1 * buttonh;
		engine::getInstance()->mGuiManager->addComponent(buttonWatch[i]);

		buttonShare[i] =  new button(0.56, 0.3f + lineoffset * (float)i, buttonw , buttonh, 0.06, "");
		buttonShare[i]->setTextureName(0, "assets/gui/images/gbutton.png");
		buttonShare[i]->setDownTextureName("assets/gui/images/gbuttondown.png");
		buttonShare[i]->setIconTextureName("assets/gui/images/upload.png", 0.675, -0.0);
		buttonShare[i]->mColored = true;
		buttonShare[i]->setTextColor(1, 1, 1, 1);
		buttonShare[i]->setColor(vec4(1, 1, 1, 1));
		buttonShare[i]->mFont = mFont;
		buttonShare[i]->mVerticalTextOffset = -0.1 * buttonh;
		engine::getInstance()->mGuiManager->addComponent(buttonShare[i]);
		

		float lineh = 1.0 / mHeight;
		float linew = 0.6;

		imageLine[i] =  new image(0.15, 0.28f + lineoffset * (float)i, linew , lineh, 0.06);
		imageLine[i]->setTextureName(0, "assets/gui/images/line.png");
		imageLine[i]->mColored = true;
		imageLine[i]->setColor(vec4(1,1,1,1));
		engine::getInstance()->mGuiManager->addComponent(imageLine[i]);

		if (i == 0)
		{
			buttonWatch[i]->mClick = showreplay0_click;
			buttonShare[i]->mClick = sharereplay0_click;
		}
		if (i == 1)
		{
			buttonWatch[i]->mClick = showreplay1_click;
			buttonShare[i]->mClick = sharereplay1_click;
		}
		if (i == 2)
		{
			buttonWatch[i]->mClick = showreplay2_click;
			buttonShare[i]->mClick = sharereplay2_click;
		}
		if (i == 3)
		{
			buttonWatch[i]->mClick = showreplay3_click;
			buttonShare[i]->mClick = sharereplay3_click;
		}
		if (i == 4)
		{
			buttonWatch[i]->mClick = showreplay4_click;
			buttonShare[i]->mClick = sharereplay4_click;
		}
		if (i == 5)
		{
			buttonWatch[i]->mClick = showreplay5_click;
			buttonShare[i]->mClick = sharereplay5_click;
		}
		if (i == 6)
		{
			buttonWatch[i]->mClick = showreplay6_click;
			buttonShare[i]->mClick = sharereplay6_click;
		}
		if (i == 7)
		{
			buttonWatch[i]->mClick = showreplay7_click;
			buttonShare[i]->mClick = sharereplay7_click;
		}
		if (i == 8)
		{
			buttonWatch[i]->mClick = showreplay8_click;
			buttonShare[i]->mClick = sharereplay8_click;
		}
		if (i == 9)
		{
			buttonWatch[i]->mClick = showreplay9_click;
			buttonShare[i]->mClick = sharereplay9_click;
		}
		if (i == 10)
			buttonWatch[i]->mClick = showreplay10_click;
		if (i == 11)
			buttonWatch[i]->mClick = showreplay11_click;
		if (i == 12)
			buttonWatch[i]->mClick = showreplay12_click;
		if (i == 13)
			buttonWatch[i]->mClick = showreplay13_click;
		if (i == 14)
			buttonWatch[i]->mClick = showreplay14_click;
		if (i == 15)
			buttonWatch[i]->mClick = showreplay15_click;
		if (i == 16)
			buttonWatch[i]->mClick = showreplay16_click;
		if (i == 17)
			buttonWatch[i]->mClick = showreplay17_click;
		if (i == 18)
			buttonWatch[i]->mClick = showreplay18_click;
		if (i == 19)
			buttonWatch[i]->mClick = showreplay19_click;
		if (i == 20)
			buttonWatch[i]->mClick = showreplay20_click;
		if (i == 21)
			buttonWatch[i]->mClick = showreplay21_click;
		if (i == 22)
			buttonWatch[i]->mClick = showreplay22_click;
		if (i == 23)
			buttonWatch[i]->mClick = showreplay23_click;
		if (i == 24)
			buttonWatch[i]->mClick = showreplay24_click;
		if (i == 25)
			buttonWatch[i]->mClick = showreplay25_click;
		if (i == 26)
			buttonWatch[i]->mClick = showreplay26_click;
		if (i == 27)
			buttonWatch[i]->mClick = showreplay27_click;
		if (i == 28)
			buttonWatch[i]->mClick = showreplay28_click;
		if (i == 29)
			buttonWatch[i]->mClick = showreplay29_click;
		if (i == 30)
			buttonWatch[i]->mClick = showreplay30_click;
		if (i == 31)
			buttonWatch[i]->mClick = showreplay31_click;
		if (i == 32)
			buttonWatch[i]->mClick = showreplay32_click;
		if (i == 33)
			buttonWatch[i]->mClick = showreplay33_click;
		if (i == 34)
			buttonWatch[i]->mClick = showreplay34_click;
		if (i == 35)
			buttonWatch[i]->mClick = showreplay35_click;
		if (i == 36)
			buttonWatch[i]->mClick = showreplay36_click;
		if (i == 37)
			buttonWatch[i]->mClick = showreplay37_click;
		if (i == 38)
			buttonWatch[i]->mClick = showreplay38_click;
		if (i == 39)
			buttonWatch[i]->mClick = showreplay39_click;
		if (i == 40)
			buttonWatch[i]->mClick = showreplay40_click;
		if (i == 41)
			buttonWatch[i]->mClick = showreplay41_click;
		if (i == 42)
			buttonWatch[i]->mClick = showreplay42_click;
		if (i == 43)
			buttonWatch[i]->mClick = showreplay43_click;
		if (i == 44)
			buttonWatch[i]->mClick = showreplay44_click;
		if (i == 45)
			buttonWatch[i]->mClick = showreplay45_click;
		if (i == 46)
			buttonWatch[i]->mClick = showreplay46_click;
		if (i == 47)
			buttonWatch[i]->mClick = showreplay47_click;
		if (i == 48)
			buttonWatch[i]->mClick = showreplay48_click;
		if (i == 49)
			buttonWatch[i]->mClick = showreplay49_click;
	}
	float lineh = 1.0 / mHeight;
	float linew = 0.6;

	imageLine[MAX_REPLAY_COUNT] =  new image(0.15, 0.28f + lineoffset * (float)MAX_REPLAY_COUNT, linew , lineh, 0.06);
	imageLine[MAX_REPLAY_COUNT]->setTextureName(0, "assets/gui/images/line.png");
	imageLine[MAX_REPLAY_COUNT]->mColored = true;
	imageLine[MAX_REPLAY_COUNT]->setColor(vec4(1,1,1,1));
	engine::getInstance()->mGuiManager->addComponent(imageLine[MAX_REPLAY_COUNT]);

	

	
	disable();
}

void bestGoalsMenu::onLanguageChanged()
{	


}


void bestGoalsMenu::enable()
{
	if (!mEnabled) 
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);		
		mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mEnabled = true;
		men->buttonPurchase->mVisible = true;	
		men->imageTopBack->mVisible = true;	
		men->imageGold->mVisible = true;	
		men->labelGold->mVisible = true;	


		buttonBack->mVisible = true;	
		buttonWorld->mVisible = true;
		buttonTodays->mVisible = true;
		buttonPlayer->mVisible = true;
	
		world_tapped(0, 0, 0, 0, false);

		if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu)) != NULL)
		{
			if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->mOnlineInvites > 0)
				if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites != NULL)
				dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites->mVisible = true;
		}

	}
}

void bestGoalsMenu::disable()
{
	if (mEnabled)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);		
		mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mEnabled = false;

		men->buttonPurchase->mVisible = false;
		men->imageTopBack->mVisible = false;
		men->imageGold->mVisible = false;	
		men->labelGold->mVisible = false;	

		buttonBack->mVisible = false;	
		buttonWorld->mVisible = false;
		buttonTodays->mVisible = false;
		buttonPlayer->mVisible = false;

		untabbestgoalssubcomponents();
	}
}

void bestGoalsMenu::back()
{
	bestgoalsmenuback_click(0, 0, 0, 0);
}



