#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Util/bitmapInterface.h"
#include "../../msA/Gui/verticalScrollBar.h"

#include "baseMenu.h"

#define MAX_REPLAY_COUNT 50

#define WORLD_REPLAY_COUNT 50
#define TODAYS_REPLAY_COUNT 5
#define PLAYER_REPLAY_COUNT 10

class bestGoalsMenu : public baseMenu
{
	
public:

	 
	bestGoalsMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();


private:
	

public:


	button* buttonBack;


	tapButton* buttonWorld;
	tapButton* buttonTodays;
	tapButton* buttonPlayer;
	
	panel* panelBack;
	verticalScrollBar* scrollBarPanelBack;

	label* labelListHeader;

	label* labelOrder[MAX_REPLAY_COUNT];
	label* labelScore[MAX_REPLAY_COUNT];
	label* labelNickName[MAX_REPLAY_COUNT];
	image* imageCountry[MAX_REPLAY_COUNT];
	button* buttonWatch[MAX_REPLAY_COUNT];
	image* imageLine[MAX_REPLAY_COUNT + 1];
	button* buttonShare[MAX_REPLAY_COUNT];

	
};
