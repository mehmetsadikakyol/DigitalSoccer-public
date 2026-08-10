#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/util/bitmapInterface.h"
#include "baseMenu.h"



void automatch_click(float x, float y, float u, float v);

void invite_click(float x, float y, float u, float v);


class playMenu : public baseMenu
{
	
public:

	 
	playMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

	virtual void update();


private:
	

public:

	float mAlphaDir;
	bool mShowGameError;

	label* labelGameError;
	button* buttonGameError;

	float mColorOffset;

	button* buttonBack;


	tapButton* buttonChallengeModes;
	tapButton* buttonScoreModes;	

	tapButton* buttonTournament;
	tapButton* buttonMultiPlayer;
	tapButton* buttonSurvival;	

	tapButton* buttonWallKick;
	tapButton* buttonRandomShoots;
	tapButton* buttonHitTargets;
	tapButton* buttonCustomDistance;


	panel* panelBack;
	image* imageStageCountry;
	image* imageCountry;

	image* imageStageIndex[3];
	label* labelStageIndex[3];

	label* labelTdifficulty;
	label* labelTstagenum;
	label* labelTstagename;
	label* labelTcountryname;

	label* labelAllStages;
	button *buttonTournamentNext;
	button *buttonTournamentPre;
	

	panel* panelSBack;
	label* labelSdifficulty;
	button *buttonDifficultyNext;
	button *buttonDifficultyPre;

	label* labelSurvivalRecord;

	label* labelOnlineScore;
	button *buttonAutoMatch;
	button *buttonInvite;
	image* imageOnlineScore;

	image* imageInvites;
	int mOnlineInvites;
};
