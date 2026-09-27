#pragma once

#include "../msA/Engine/engine.h"
#include "../msA/Gui/tapButton.h"
#include "../msA/Gui/panel.h"

void pauseGame_click(float x, float y, float u, float v);

#define MAX_SURVIVAL_BALL 5

class shotInputs 
{
	
public:

	
	
	shotInputs();

	void update();
	
	void render();
	
	void load();

	void chooseRightFoot();

	void chooseLeftFoot();

	void updateTeamNames();

	void resreshSurvivalComps();

	void showLostConnectionScreen();
	
	button* buttonTurnRight;
	button* buttonTurnLeft;
	image* imageTempLeftGlow;
	button* buttonAim;

	button* buttonSkipTutorial;

	tapButton* buttonLeftFoot;
	tapButton* buttonRightFoot;

    image* imagePowerLines;
	image* imagePowerBack;
	image* imagePowerFront;



	image* replayImage;
	
	
	button* buttonOk;
	
	button* buttonStopReplay;
    
    button* buttonPause;

	panel* panelConnectionBack;
	button* buttonConnectionLost;
	label* labelConnectionLostInfo;


	panel* panelBack;
	label* labelPaused;
	button* buttonResume;
	button* buttonQuit;

	image* imagePauseHeaderLine;
	
	bool mLoaded;
	float mShotPowerPercent;
	float mPowerBarIgnoreTimer;

	label* labelTeam;
	label* labelRivalTeam;

	label* labelTeamScore;
	label* labelRivalTeamScore;

	label* labelTire;

	panel* panelScoreBack;

	image* imageCountry;
	image* imageRivalCountry;


	label* labelBallLeft;
	label* labelSurvivalScore;
	image* imageBallLeft[MAX_SURVIVAL_BALL];

	label* labelGoalKeeperUpgraded;

	label* labelOtherPlayerTurn;
	image* imageOtherPlayer;

	image* imageShootPowerImlec;

	float mGoalKeeperUpgradedTimer;

	panel* panelTutorialBack;
	label* labelTutorialInfo;

	std::vector<int> mPausedSounds;
};
