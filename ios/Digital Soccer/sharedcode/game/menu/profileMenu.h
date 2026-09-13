#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Util/bitmapInterface.h"
#include "baseMenu.h"

#define SHIRT_TYPE_COUNT 6
#define SHORT_TYPE_COUNT 4
#define SOCK_TYPE_COUNT 2
#define HAIR_TYPE_COUNT 4
#define SKIN_TYPE_COUNT 5
#define SHOE_TYPE_COUNT 5
#define BALL_TYPE_COUNT 3


enum ColorTypeEnum
{
	PrimaryShirtColor				= 0,
	SecondaryShirtColor				= 1,
	TextColor						= 2,
	PrimaryShortColor				= 3,
	SecondaryShortColor				= 4,
	PrimarySockColor				= 5,
	SecondarySockColor				= 6,
	HairColor						= 7
};

class profileMenu : public baseMenu
{
	
public:

	 
	profileMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();


private:
	

public:

	int mUpgradeType;

	ColorTypeEnum mCurrentColorType;

	button* buttonBack;

	label* labelNotEnough;
	button* buttonNotEnoughBack;
	button* buttonNotEnoughBuy;

	tapButton* buttonHead;
	tapButton* buttonShirt;
	tapButton* buttonShort;
	tapButton* buttonSock;
	tapButton* buttonSkills;


	tapButton* buttonShirtType;
	tapButton* buttonShirtPriColor;
	tapButton* buttonShirtSecColor;
	tapButton* buttonShirtTextColor;
	tapButton* buttonShirtText;

	tapButton* buttonShortType;
	tapButton* buttonShortPriColor;
	tapButton* buttonShortSecColor;

	tapButton* buttonSockType;
	tapButton* buttonSockPriColor;
	tapButton* buttonSockSecColor;

	tapButton* buttonHairType;
	tapButton* buttonHairColor;
	tapButton* buttonSkinType;
	tapButton* buttonCountry;

	tapButton* buttonOffensiveSkills;
	tapButton* buttonDefensiveSkills;
	tapButton* buttonShoeType;
	tapButton* buttonBallType;
	

	image* imageColorPick;
	image* imageColorPickSign;
	bitmapInterface* interfaceColorPick;

	button* buttonShirtNumberNext;
	button* buttonShirtNumberPre;
	image* imageShirtNumber;
	image* imageShirtNumberSecond;

		
	button* buttonCountryNext;
	button* buttonCountryPre;
	image* imageCountry;

	panel* panelBack;
	panel* panelRightBack;

	label* labelShootPower;
	label* labelSwerve;
	label* labelPokerFace;

	stepProgressBar* stepProgressBarShootPower;
	stepProgressBar* stepProgressBarSwerve;
	stepProgressBar* stepProgressBarPokerFace;

	button* buttonShootPowerUp;
	button* buttonSwerveUp;
	button* buttonPokerFaceUp;

	image* imageGoldShootPowerUp;
	image* imageGoldSwerveUp;
	image* imageGoldPokerFaceUp;

	label* labelGoldShootPowerUp;
	label* labelGoldSwerveUp;
	label* labelGoldPokerFaceUp;

	label* labelNextShootPowerUp;
	label* labelNextSwerveUp;
	label* labelNextPokerFaceUp;

	image* imageNextShootPowerUp;
	image* imageNextSwerveUp;
	image* imageNextPokerFaceUp;

	tapButton* tabButtonShirtTypes[SHIRT_TYPE_COUNT];

	tapButton* tabButtonShortTypes[SHORT_TYPE_COUNT];

	tapButton* tabButtonSockTypes[SOCK_TYPE_COUNT];

	tapButton* tabButtonHairTypes[HAIR_TYPE_COUNT];

	tapButton* tabButtonSkinTypes[SKIN_TYPE_COUNT];

	tapButton* tabButtonShoeTypes[SHOE_TYPE_COUNT];
	label* labelShoeTypes[SHOE_TYPE_COUNT];
	button* buttonUnlockShoeTypes[SHOE_TYPE_COUNT];
	label* labelGoldShoeTypes[SHOE_TYPE_COUNT];
	image* imageGoldShoeTypes[SHOE_TYPE_COUNT];

	tapButton* tabButtonBallTypes[BALL_TYPE_COUNT];
	label* labelBallTypes[BALL_TYPE_COUNT];
	button* buttonUnlockBallTypes[BALL_TYPE_COUNT];
	label* labelGoldBallTypes[BALL_TYPE_COUNT];
	image* imageGoldBallTypes[BALL_TYPE_COUNT];
	
};
