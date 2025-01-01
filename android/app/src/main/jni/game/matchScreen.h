#pragma once

#include "../msA/Engine/engine.h"
#include "../msA/Gui/tapButton.h"
#include "../msA/Gui/panel.h"

void pauseGame_click(float x, float y, float u, float v);

class matchScreen 
{
	
public:

	
	
	matchScreen();

	void update();

	void updateOnline();

	void updatePostGame();

	void updateOnlinePostGame();
	
	void render();

	void renderPostGame();
	
	void load();



	image* imageBack;

	label* labelVs;
	label* labelLoading;
	label* labelTeam;
	label* labelRivalTeam;
	image* imageCountry;
	image* imageRivalCountry;

	label* labelShootPower;
	label* labelSwerve;
	label* labelPokerFace;
	label* labelSize;
	label* labelSpeed;
	label* labelAnticipation;

	label* labelShootPowerVal;
	label* labelSwerveVal;
	label* labelPokerFaceVal;
	label* labelSizeVal;
	label* labelSpeedVal;
	label* labelAnticipationVal;

	label* labelShootPowerValRival;
	label* labelSwerveValRival;
	label* labelPokerFaceValRival;
	label* labelSizeValRival;
	label* labelSpeedValRival;
	label* labelAnticipationValRival;

	label* labelResultScore;

	label* labelSuccessVal;

	label* labelFailVal;

	label* labelWin;
	label* labelDraw;
	label* labelLose;

	label* labelPlusPoints;
	image* imagePlusPoints;

	button* buttonContinue;

	/////////////////////////////////
	image* imageAvatar;
	image* imageRivalAvatar;

	label* labelGameNick;
	label* labelGameRivalNick;
	
	label* labelOnlinePoints;
	label* labelRivalOnlinePoints;

	image* imageOnlinePoints;
	image* imageRivalOnlinePoints;
	
};
