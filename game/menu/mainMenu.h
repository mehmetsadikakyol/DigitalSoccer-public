#pragma once

#include "../../msA/Engine/engine.h"
#include "baseMenu.h"

#define MAX_SAVED_GAME 5

void dailybonusclose_click(float x, float y, float u, float v);

void giftclose_click(float x, float y, float u, float v, bool playsound); //kritik

void gift_click(float x, float y, float u, float v, bool playsound); //kritik

void gameserviceesclose_click(float x, float y, float u, float v);

void askForExit();

void askForRate();

void askForConnect();

class mainMenu : public baseMenu
{
	
public:

	 
	mainMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

	void enableDailyBonusIfAvailable();

	void updateGoldLabel();

	virtual void update();

private:
	

public:

	button* buttonExternalAds;

	button* buttonSignIn;
	button* buttonSignOut;

	button* buttonDailyBonus;

	button* buttonGift;


	button* buttonSaveLoad;

	button* buttonSoundOn;
	button* buttonSoundOff;

	button* buttonPurchase;
	button* buttonBack;

	button* buttonMoreApps;

	button* buttonPlay;

	button* buttonHighScores;

	button* buttonPlayerProfile;

	button* buttonBestGoals;

	image* imageTopBack;
	image* imageBottomBack;

	panel* panelPopUpBack;

	image* imageGold;
	label* labelGold;

	label* exitInfo;

	button* buttonYes;

	button* buttonNo;

    label* connectInfo;
    button* buttonConnectInfoOk;
    
	label* rateInfo;
	button* buttonRateYes;
	button* buttonRateNo;

	button* buttonTellFriends;
	label* labelTellFriends;

	panel* panelGift;
	button* buttonGiftClose;
	image* imageGiftLines[3];
	image* imageCompanies[4];
	label* labelCompanies[4];
	image* imageCompBonuses[4];
	label* labelCompBonuses[4];
	button* buttonCompBonuses[4];
	image* imageCheckedCompBonuses[4];

	panel* panelDailyBonus;
	button* buttonDailyBonusClose;
	label* labelDailyBonus;
	image* imageDaliyBonusHeaderLine;


	image* imageSquareLines[5][4];
	image* imageBonuses[5];
	label* labelBonuses[5];
	image* imageCheckedBonuses[5];
	button* buttonCollectBonuses[5];
	label* labelDays[5];
	label* labelTimeLeft[5];


	label* gameServiceInfo;
	button* buttonAchivements;
	button* buttonLeaderboards;
	image* imageLineGameService;
	button* buttonCloseGameService;

	int mFirstYear, mFirstMonth, mFirstDay;
	int mFirstHour, mFirstMinute, mFirstSecond;

	panel* panelSaveLoadBack;
	label* labelSavedDate[MAX_SAVED_GAME];
	label* labelSavedName[MAX_SAVED_GAME];
	button* buttonLoadSavedGame[MAX_SAVED_GAME];
	image* imageSaveLoadLines[MAX_SAVED_GAME];
	label* labelSavedGameHeader;
	button* buttonSaveNewName;
	button* buttonCloseSavedGames;
};
