
#include "profileMenu.h"
#include "../footballCraftApp.h"
#include "../../msA/Util/profileRepository.h"
#include "../../msA/Util/flags.h"
#include <sstream>


void untabsubcomponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	men->imageColorPick->mVisible = false;
	men->imageColorPickSign->mVisible = false;
	app->mNickNameEditTextVisibilityRequest = 2;
	app->mTeamNameEditTextVisibilityRequest = 2;
	men->buttonShirtNumberNext->mVisible = false;
	men->buttonShirtNumberPre->mVisible = false;
	men->imageShirtNumber->mVisible = false;
	men->imageShirtNumberSecond->mVisible = false;
	men->buttonCountryNext->mVisible = false;
	men->buttonCountryPre->mVisible = false; 
	men->imageCountry->mVisible = false;
	men->panelBack->mVisible = false;
	men->labelShootPower->mVisible = false;
	men->labelSwerve->mVisible = false;
	men->labelPokerFace->mVisible = false;
	men->stepProgressBarShootPower->mVisible = false;
	men->stepProgressBarSwerve->mVisible = false;
	men->stepProgressBarPokerFace->mVisible = false;
	men->buttonShootPowerUp->mVisible = false;
	men->buttonSwerveUp->mVisible = false;
	men->buttonPokerFaceUp->mVisible = false;
	men->imageGoldShootPowerUp->mVisible = false;
	men->imageGoldSwerveUp->mVisible = false;
	men->imageGoldPokerFaceUp->mVisible = false;
	men->labelGoldShootPowerUp->mVisible = false;
	men->labelGoldSwerveUp->mVisible = false;
	men->labelGoldPokerFaceUp->mVisible = false;
	men->labelNextShootPowerUp->mVisible = false;
	men->labelNextSwerveUp->mVisible = false;
	men->labelNextPokerFaceUp->mVisible = false;
	men->imageNextShootPowerUp->mVisible = false;
	men->imageNextSwerveUp->mVisible = false;
	men->imageNextPokerFaceUp->mVisible = false;
	men->labelNotEnough->mVisible = false;
	men->buttonNotEnoughBack->mVisible = false;
	men->buttonNotEnoughBuy->mVisible = false;
	men->panelRightBack->mVisible = false;
	
	
	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{
		men->tabButtonShirtTypes[i]->mVisible = false;		
	}

	for (int i = 0; i < SHORT_TYPE_COUNT; i++)
	{
		men->tabButtonShortTypes[i]->mVisible = false;		
	}

	for (int i = 0; i < SOCK_TYPE_COUNT; i++)
	{
		men->tabButtonSockTypes[i]->mVisible = false;		
	}

	for (int i = 0; i < HAIR_TYPE_COUNT; i++)
	{
		men->tabButtonHairTypes[i]->mVisible = false;		
	}

	for (int i = 0; i < SKIN_TYPE_COUNT; i++)
	{
		men->tabButtonSkinTypes[i]->mVisible = false;		
	}

	for (int i = 0; i < SHOE_TYPE_COUNT; i++)
	{
		men->tabButtonShoeTypes[i]->mVisible = false;	
		men->labelShoeTypes[i]->mVisible = false;	
		men->buttonUnlockShoeTypes[i]->mVisible = false;	
		men->labelGoldShoeTypes[i]->mVisible = false;	
		men->imageGoldShoeTypes[i]->mVisible = false;	
		
	}

	for (int i = 0; i < BALL_TYPE_COUNT; i++)
	{
		men->tabButtonBallTypes[i]->mVisible = false;	
		men->labelBallTypes[i]->mVisible = false;	
		men->buttonUnlockBallTypes[i]->mVisible = false;	
		men->labelGoldBallTypes[i]->mVisible = false;	
		men->imageGoldBallTypes[i]->mVisible = false;	
		
	}

}

void untabdowncomponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	men->buttonShirtType->mVisible = false;
	men->buttonShirtPriColor->mVisible = false;
	men->buttonShirtSecColor->mVisible = false;
	men->buttonShirtTextColor->mVisible = false;
	men->buttonShirtText->mVisible = false;

	men->buttonShortType->mVisible = false;
	men->buttonShortPriColor->mVisible = false;
	men->buttonShortSecColor->mVisible = false;

	men->buttonSockType->mVisible = false;
	men->buttonSockPriColor->mVisible = false;
	men->buttonSockSecColor->mVisible = false;

	men->buttonHairType->mVisible = false;
	men->buttonHairColor->mVisible = false;
	men->buttonSkinType->mVisible = false;
	men->buttonCountry->mVisible = false;
	

	men->buttonOffensiveSkills->mVisible = false;
	men->buttonDefensiveSkills->mVisible = false;
	men->buttonShoeType->mVisible = false;
	men->buttonBallType->mVisible = false;

}

void profilemenuback_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mProfile->saveProfile();

	app->mGui->setMenu(gui::MainMenu);

}

void refreshSkillUpgradeComponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	int powerbonus = 0;
	int swervebonus = 0;
	int pokerfacebonus = 0;

	if (men->mUpgradeType == 0)
	{
		
		if (app->mPlayer->mShoeType == 1 || app->mPlayer->mShoeType == 3)
			powerbonus = 1;
		if (app->mPlayer->mShoeType == 4)
			powerbonus = 2;

		if (app->mPlayer->mShoeType == 2 || app->mPlayer->mShoeType == 3)
			swervebonus = 1;
		if (app->mPlayer->mShoeType == 4)
			swervebonus = 2;

		if (app->mPlayer->mBallType == 1)
			pokerfacebonus = 1;
		if (app->mPlayer->mBallType == 2)
			pokerfacebonus = 2;
	}

	int val1 = app->mProfile->mShotPowerStars;
	int val2 = app->mProfile->mSwerveStars;
	int val3 = app->mProfile->mPokerFaceStars;
	{
		std::stringstream spow;
		spow << "Shoot Power : ";
		spow << val1 + powerbonus;
		men->labelShootPower->mText = spow.str();

		std::stringstream sswe;
		sswe << "Swerve : ";
		sswe << val2 + swervebonus;
		men->labelSwerve->mText = sswe.str();

		std::stringstream spok;
		spok << "Poker Face : ";
		spok << val3 + pokerfacebonus;
		men->labelPokerFace->mText = spok.str();
	}
	if (men->mUpgradeType == 1)
	{
		val1 = app->mProfile->mKeeperSizeStars;
		val2 = app->mProfile->mKeeperSpeedStars;
		val3 = app->mProfile->mKeeperAnticipitationStars;
		{
			std::stringstream spow;
			spow << "Size : ";
			spow << val1;
			men->labelShootPower->mText = spow.str();

			std::stringstream sswe;
			sswe << "Speed : ";
			sswe << val2;
			men->labelSwerve->mText = sswe.str();

			std::stringstream spok;
			spok << "Anticipation : ";
			spok << val3;
			men->labelPokerFace->mText = spok.str();
		}
	}

	float w, h;
	std::stringstream goldtext;
	goldtext << ((val1 + 1) * 12500);
	men->mFont->getTextSize(goldtext.str(), &w, &h);
	men->labelGoldShootPowerUp->mText = goldtext.str();
	men->labelGoldShootPowerUp->mLeft = men->imageGoldShootPowerUp->mLeft - men->imageGoldShootPowerUp->mWidth * 0.25 - (w / men->mWidth);

	std::stringstream goldtext2;
	goldtext2 << ((val2 + 1) * 12500);
	men->mFont->getTextSize(goldtext2.str(), &w, &h);
	men->labelGoldSwerveUp->mText = goldtext2.str();
	men->labelGoldSwerveUp->mLeft = men->imageGoldShootPowerUp->mLeft - men->imageGoldShootPowerUp->mWidth * 0.25 - (w / men->mWidth);

	std::stringstream goldtext3;
	goldtext3 << ((val3 + 1) * 12500);
	men->mFont->getTextSize(goldtext3.str(), &w, &h);
	men->labelGoldPokerFaceUp->mText = goldtext3.str();
	men->labelGoldPokerFaceUp->mLeft = men->imageGoldShootPowerUp->mLeft - men->imageGoldShootPowerUp->mWidth * 0.25 - (w / men->mWidth);

	std::stringstream nextup;
	nextup << val1 + powerbonus;
	nextup << "      ";
	nextup << val1 + 1 + powerbonus;
	men->mFont->getTextSize(nextup.str(), &w, &h);
	men->labelNextShootPowerUp->mText = nextup.str();
	men->labelNextShootPowerUp->mLeft = men->buttonShootPowerUp->mLeft + men->buttonShootPowerUp->mWidth * 0.5 - (w / men->mWidth) * 0.5;

	std::stringstream nextup2;
	nextup2 << val2 + swervebonus;
	nextup2 << "      ";
	nextup2 << val2 + 1 + swervebonus;
	men->mFont->getTextSize(nextup2.str(), &w, &h);
	men->labelNextSwerveUp->mText = nextup2.str();
	men->labelNextSwerveUp->mLeft = men->buttonShootPowerUp->mLeft + men->buttonShootPowerUp->mWidth * 0.5 - (w / men->mWidth) * 0.5;

	std::stringstream nextup3;
	nextup3 << val3 + pokerfacebonus;
	nextup3 << "      ";
	nextup3 << val3 + 1 + pokerfacebonus;	
	men->mFont->getTextSize(nextup3.str(), &w, &h);
	men->labelNextPokerFaceUp->mText = nextup3.str();
	men->labelNextPokerFaceUp->mLeft = men->buttonShootPowerUp->mLeft + men->buttonShootPowerUp->mWidth * 0.5 - (w / men->mWidth) * 0.5;

	
	men->stepProgressBarShootPower->setValue(val1);
	men->stepProgressBarSwerve->setValue(val2);
	men->stepProgressBarPokerFace->setValue(val3);



	men->stepProgressBarShootPower->setBonusValue(powerbonus);
	men->stepProgressBarSwerve->setBonusValue(swervebonus);
	men->stepProgressBarPokerFace->setBonusValue(pokerfacebonus);

	if (val1 == 10)
	{
		men->labelNextShootPowerUp->mVisible = false;
		men->labelGoldShootPowerUp->mVisible = false;
		men->imageGoldShootPowerUp->mVisible = false;
		men->imageNextShootPowerUp->mVisible = false;
		men->buttonShootPowerUp->mVisible = false;
	}
	if (val2 == 10)
	{
		men->labelNextSwerveUp->mVisible = false;
		men->labelGoldSwerveUp->mVisible = false;
		men->imageGoldSwerveUp->mVisible = false;
		men->imageNextSwerveUp->mVisible = false;
		men->buttonSwerveUp->mVisible = false;
	}
	if (val3 == 10)
	{
		men->labelNextPokerFaceUp->mVisible = false;
		men->labelGoldPokerFaceUp->mVisible = false;
		men->imageGoldPokerFaceUp->mVisible = false;
		men->imageNextPokerFaceUp->mVisible = false;
		men->buttonPokerFaceUp->mVisible = false;
	}
	mainMenu* menmain = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	menmain->updateGoldLabel();
}


void shootpowerup_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	if (men->mUpgradeType == 0)
	{
		int price = (app->mProfile->mShotPowerStars + 1) * 12500;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mShotPowerStars ++;
			app->mProfile->saveProfile();
			refreshSkillUpgradeComponents();
		}
		else
		{
			untabsubcomponents();
			men->panelBack->mVisible = true;

			men->labelNotEnough->mVisible = true;
			men->buttonNotEnoughBack->mVisible = true;
			men->buttonNotEnoughBuy->mVisible = true;
		}
	}
	else
	{
		int price = (app->mProfile->mKeeperSizeStars + 1) * 12500;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mKeeperSizeStars ++;
			app->mProfile->saveProfile();
			refreshSkillUpgradeComponents();
		}
		else
		{
			untabsubcomponents();
			men->panelBack->mVisible = true;

			men->labelNotEnough->mVisible = true;
			men->buttonNotEnoughBack->mVisible = true;
			men->buttonNotEnoughBuy->mVisible = true;
		}
	}
}

void swerveup_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	if (men->mUpgradeType == 0)
	{
		int price = (app->mProfile->mSwerveStars + 1) * 12500;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mSwerveStars ++;
			app->mProfile->saveProfile();
			refreshSkillUpgradeComponents();
		}
		else
		{
			untabsubcomponents();
			men->panelBack->mVisible = true;

			men->labelNotEnough->mVisible = true;
			men->buttonNotEnoughBack->mVisible = true;
			men->buttonNotEnoughBuy->mVisible = true;
		}
	}
	else
	{
		int price = (app->mProfile->mKeeperSpeedStars + 1) * 12500;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mKeeperSpeedStars ++;
			app->mProfile->saveProfile();
			refreshSkillUpgradeComponents();
		}
		else
		{
			untabsubcomponents();
			men->panelBack->mVisible = true;

			men->labelNotEnough->mVisible = true;
			men->buttonNotEnoughBack->mVisible = true;
			men->buttonNotEnoughBuy->mVisible = true;
		}
	}
}

void pokerfaceup_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	if (men->mUpgradeType == 0)
	{
		int price = (app->mProfile->mPokerFaceStars + 1) * 12500;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mPokerFaceStars ++;
			app->mProfile->saveProfile();
			refreshSkillUpgradeComponents();
		}
		else
		{
			untabsubcomponents();
			men->panelBack->mVisible = true;

			men->labelNotEnough->mVisible = true;
			men->buttonNotEnoughBack->mVisible = true;
			men->buttonNotEnoughBuy->mVisible = true;
		}
	}
	else
	{
		int price = (app->mProfile->mKeeperAnticipitationStars + 1) * 12500;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mKeeperAnticipitationStars ++;
			app->mProfile->saveProfile();
			refreshSkillUpgradeComponents();
		}
		else
		{
			untabsubcomponents();
			men->panelBack->mVisible = true;

			men->labelNotEnough->mVisible = true;
			men->buttonNotEnoughBack->mVisible = true;
			men->buttonNotEnoughBuy->mVisible = true;
		}
	}
}


void checkshirtnumberbuttonsenable()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mShirtNumber <= 2)
		men->buttonShirtNumberPre->mEnabled = false;
	else 
		men->buttonShirtNumberPre->mEnabled = true;

	if (app->mProfile->mShirtNumber >= 18)
		men->buttonShirtNumberNext->mEnabled = false;
	else 
		men->buttonShirtNumberNext->mEnabled = true;
}

void checkcountrybuttonsenable()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	int countryindex  = flags::getCountryIndex(app->mProfile->mCountry);
	if (countryindex <= 0)
		men->buttonCountryPre->mEnabled = false;
	else 
		men->buttonCountryPre->mEnabled = true;

	if (countryindex >= MAX_FLAGS - 1)
		men->buttonCountryNext->mEnabled = false;
	else 
		men->buttonCountryNext->mEnabled = true;
}


void socktype1_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mSockType  = 0;
	app->mPlayer->mSockType = app->mProfile->mSockType;

	for (int i = 0; i < SOCK_TYPE_COUNT; i++)
	{	
		men->tabButtonSockTypes[i]->mTapped = false;
	}
	men->tabButtonSockTypes[app->mProfile->mSockType]->mTapped = true;
	app->mProfile->saveProfile();
}

void socktype2_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mSockType  = 1;
	app->mPlayer->mSockType = app->mProfile->mSockType;

	for (int i = 0; i < SOCK_TYPE_COUNT; i++)
	{	
		men->tabButtonSockTypes[i]->mTapped = false;
	}
	men->tabButtonSockTypes[app->mProfile->mSockType]->mTapped = true;
	app->mProfile->saveProfile();
}

void balltype1_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mBallType  = 0;
	app->mPlayer->mBallType = app->mProfile->mBallType;

	for (int i = 0; i < BALL_TYPE_COUNT; i++)
	{	
		men->tabButtonBallTypes[i]->mTapped = false;
	}
	men->tabButtonBallTypes[app->mProfile->mBallType]->mTapped = true;
	app->mProfile->saveProfile();
}

void balltype2_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mBallType  = 1;
	app->mPlayer->mBallType = app->mProfile->mBallType;

	for (int i = 0; i < BALL_TYPE_COUNT; i++)
	{	
		men->tabButtonBallTypes[i]->mTapped = false;
	}
	men->tabButtonBallTypes[app->mProfile->mBallType]->mTapped = true;
	app->mProfile->saveProfile();
}


void balltype3_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mBallType  = 2;
	app->mPlayer->mBallType = app->mProfile->mBallType;

	for (int i = 0; i < BALL_TYPE_COUNT; i++)
	{	
		men->tabButtonBallTypes[i]->mTapped = false;
	}
	men->tabButtonBallTypes[app->mProfile->mBallType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shoetype1_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShoeType  = 0;
	app->mPlayer->mShoeType = app->mProfile->mShoeType;

	for (int i = 0; i < SHOE_TYPE_COUNT; i++)
	{	
		men->tabButtonShoeTypes[i]->mTapped = false;
	}
	men->tabButtonShoeTypes[app->mProfile->mShoeType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shoetype2_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));


	engine::getInstance()->mSoundManager->playSound(0);

	
	app->mProfile->mShoeType  = 1;
	app->mPlayer->mShoeType = app->mProfile->mShoeType;

	for (int i = 0; i < SHOE_TYPE_COUNT; i++)
	{	
		men->tabButtonShoeTypes[i]->mTapped = false;
	}
	men->tabButtonShoeTypes[app->mProfile->mShoeType]->mTapped = true;
	app->mProfile->saveProfile();

}

void shoetype3_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShoeType  = 2;
	app->mPlayer->mShoeType = app->mProfile->mShoeType;

	for (int i = 0; i < SHOE_TYPE_COUNT; i++)
	{	
		men->tabButtonShoeTypes[i]->mTapped = false;
	}
	men->tabButtonShoeTypes[app->mProfile->mShoeType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shoetype4_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShoeType  = 3;
	app->mPlayer->mShoeType = app->mProfile->mShoeType;

	for (int i = 0; i < SHOE_TYPE_COUNT; i++)
	{	
		men->tabButtonShoeTypes[i]->mTapped = false;
	}
	men->tabButtonShoeTypes[app->mProfile->mShoeType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shoetype5_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShoeType  = 4;
	app->mPlayer->mShoeType = app->mProfile->mShoeType;

	for (int i = 0; i < SHOE_TYPE_COUNT; i++)
	{	
		men->tabButtonShoeTypes[i]->mTapped = false;
	}
	men->tabButtonShoeTypes[app->mProfile->mShoeType]->mTapped = true;
	app->mProfile->saveProfile();
}

void unlockball1_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	int price = 125000;

	if (app->mProfile->mGold >= price)
	{
		app->mProfile->mGold -= price;
		app->mProfile->mUnlockedBalls[1] = 1;
		men->tabButtonBallTypes[1]->mEnabled = true;
		balltype2_tapped(x,y,u,v);
		app->mProfile->saveProfile();
		
		men->buttonUnlockBallTypes[1]->mVisible = false;
		men->labelGoldBallTypes[1]->mVisible = false;
		men->imageGoldBallTypes[1]->mVisible = false;
		
		mainMenu* mainmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mainmen->updateGoldLabel();
	}
	else
	{
		untabsubcomponents();
		men->panelBack->mVisible = true;

		men->labelNotEnough->mVisible = true;
		men->buttonNotEnoughBack->mVisible = true;
		men->buttonNotEnoughBuy->mVisible = true;
	}
}

void unlockball2_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	int price = 375000;

	if (app->mProfile->mGold >= price)
	{
		app->mProfile->mGold -= price;
		app->mProfile->mUnlockedBalls[2] = 1;
		men->tabButtonBallTypes[2]->mEnabled = true;
		balltype3_tapped(x,y,u,v);
		app->mProfile->saveProfile();
		
		men->buttonUnlockBallTypes[2]->mVisible = false;
		men->labelGoldBallTypes[2]->mVisible = false;
		men->imageGoldBallTypes[2]->mVisible = false;
		
		mainMenu* mainmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mainmen->updateGoldLabel();
	}
	else
	{
		untabsubcomponents();
		men->panelBack->mVisible = true;

		men->labelNotEnough->mVisible = true;
		men->buttonNotEnoughBack->mVisible = true;
		men->buttonNotEnoughBuy->mVisible = true;
	}
}

void unlockshoe1_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	int price = 125000;

	if (app->mProfile->mGold >= price)
	{
		app->mProfile->mGold -= price;
		app->mProfile->mUnlockedShoes[1] = 1;
		men->tabButtonShoeTypes[1]->mEnabled = true;
		shoetype2_tapped(x,y,u,v);
		app->mProfile->saveProfile();
		
		men->buttonUnlockShoeTypes[1]->mVisible = false;
		men->labelGoldShoeTypes[1]->mVisible = false;
		men->imageGoldShoeTypes[1]->mVisible = false;
		
		mainMenu* mainmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mainmen->updateGoldLabel();
	}
	else
	{
		untabsubcomponents();
		men->panelBack->mVisible = true;

		men->labelNotEnough->mVisible = true;
		men->buttonNotEnoughBack->mVisible = true;
		men->buttonNotEnoughBuy->mVisible = true;
	}
}


void unlockshoe2_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	int price = 125000;

	if (app->mProfile->mGold >= price)
	{
		app->mProfile->mGold -= price;
		app->mProfile->mUnlockedShoes[2] = 1;
		men->tabButtonShoeTypes[2]->mEnabled = true;
		shoetype3_tapped(x,y,u,v);
		app->mProfile->saveProfile();
		
		men->buttonUnlockShoeTypes[2]->mVisible = false;
		men->labelGoldShoeTypes[2]->mVisible = false;
		men->imageGoldShoeTypes[2]->mVisible = false;

		mainMenu* mainmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mainmen->updateGoldLabel();
	}
	else
	{
		untabsubcomponents();
		men->panelBack->mVisible = true;

		men->labelNotEnough->mVisible = true;
		men->buttonNotEnoughBack->mVisible = true;
		men->buttonNotEnoughBuy->mVisible = true;
	}
}

void unlockshoe3_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	int price = 375000;

	if (app->mProfile->mGold >= price)
	{
		app->mProfile->mGold -= price;
		app->mProfile->mUnlockedShoes[3] = 1;
		men->tabButtonShoeTypes[3]->mEnabled = true;
		shoetype4_tapped(x,y,u,v);
		app->mProfile->saveProfile();
		
		men->buttonUnlockShoeTypes[3]->mVisible = false;
		men->labelGoldShoeTypes[3]->mVisible = false;
		men->imageGoldShoeTypes[3]->mVisible = false;

		mainMenu* mainmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mainmen->updateGoldLabel();
	}
	else
	{
		untabsubcomponents();
		men->panelBack->mVisible = true;

		men->labelNotEnough->mVisible = true;
		men->buttonNotEnoughBack->mVisible = true;
		men->buttonNotEnoughBuy->mVisible = true;
	}
}


void unlockshoe4_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	int price = 1250000;

	if (app->mProfile->mGold >= price)
	{
		app->mProfile->mGold -= price;
		app->mProfile->mUnlockedShoes[4] = 1;
		men->tabButtonShoeTypes[4]->mEnabled = true;
		shoetype5_tapped(x,y,u,v);
		app->mProfile->saveProfile();
		
		men->buttonUnlockShoeTypes[4]->mVisible = false;
		men->labelGoldShoeTypes[4]->mVisible = false;
		men->imageGoldShoeTypes[4]->mVisible = false;

		mainMenu* mainmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mainmen->updateGoldLabel();
	}
	else
	{
		untabsubcomponents();
		men->panelBack->mVisible = true;

		men->labelNotEnough->mVisible = true;
		men->buttonNotEnoughBack->mVisible = true;
		men->buttonNotEnoughBuy->mVisible = true;
	}
}

void skintype1_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mSkinType  = 0;
	app->mPlayer->mSkinType = app->mProfile->mSkinType;

	for (int i = 0; i < SKIN_TYPE_COUNT; i++)
	{	
		men->tabButtonSkinTypes[i]->mTapped = false;
	}
	men->tabButtonSkinTypes[app->mProfile->mSkinType]->mTapped = true;
	app->mProfile->saveProfile();
}

void skintype2_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mSkinType  = 1;
	app->mPlayer->mSkinType = app->mProfile->mSkinType;

	for (int i = 0; i < SKIN_TYPE_COUNT; i++)
	{	
		men->tabButtonSkinTypes[i]->mTapped = false;
	}
	men->tabButtonSkinTypes[app->mProfile->mSkinType]->mTapped = true;
	app->mProfile->saveProfile();
}

void skintype3_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mSkinType  = 2;
	app->mPlayer->mSkinType = app->mProfile->mSkinType;

	for (int i = 0; i < SKIN_TYPE_COUNT; i++)
	{	
		men->tabButtonSkinTypes[i]->mTapped = false;
	}
	men->tabButtonSkinTypes[app->mProfile->mSkinType]->mTapped = true;
	app->mProfile->saveProfile();
}

void skintype4_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mSkinType  = 3;
	app->mPlayer->mSkinType = app->mProfile->mSkinType;

	for (int i = 0; i < SKIN_TYPE_COUNT; i++)
	{	
		men->tabButtonSkinTypes[i]->mTapped = false;
	}
	men->tabButtonSkinTypes[app->mProfile->mSkinType]->mTapped = true;
	app->mProfile->saveProfile();
}

void skintype5_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mSkinType  = 4;
	app->mPlayer->mSkinType = app->mProfile->mSkinType;

	for (int i = 0; i < SKIN_TYPE_COUNT; i++)
	{	
		men->tabButtonSkinTypes[i]->mTapped = false;
	}
	men->tabButtonSkinTypes[app->mProfile->mSkinType]->mTapped = true;
	app->mProfile->saveProfile();
}

void hairtype1_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mHairType  = 0;
	app->mPlayer->mHairType = app->mProfile->mHairType;

	for (int i = 0; i < HAIR_TYPE_COUNT; i++)
	{	
		men->tabButtonHairTypes[i]->mTapped = false;
	}
	men->tabButtonHairTypes[app->mProfile->mHairType]->mTapped = true;
	app->mProfile->saveProfile();
}

void hairtype2_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mHairType  = 1;
	app->mPlayer->mHairType = app->mProfile->mHairType;

	for (int i = 0; i < HAIR_TYPE_COUNT; i++)
	{	
		men->tabButtonHairTypes[i]->mTapped = false;
	}
	men->tabButtonHairTypes[app->mProfile->mHairType]->mTapped = true;
	app->mProfile->saveProfile();
}

void hairtype3_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mHairType  = 2;
	app->mPlayer->mHairType = app->mProfile->mHairType;

	for (int i = 0; i < HAIR_TYPE_COUNT; i++)
	{	
		men->tabButtonHairTypes[i]->mTapped = false;
	}
	men->tabButtonHairTypes[app->mProfile->mHairType]->mTapped = true;
	app->mProfile->saveProfile();
}

void hairtype4_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mHairType  = 3;
	app->mPlayer->mHairType = app->mProfile->mHairType;

	for (int i = 0; i < HAIR_TYPE_COUNT; i++)
	{	
		men->tabButtonHairTypes[i]->mTapped = false;
	}
	men->tabButtonHairTypes[app->mProfile->mHairType]->mTapped = true;
	app->mProfile->saveProfile();
}


void shorttype1_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShortType  = 0;
	app->mPlayer->mShortType = app->mProfile->mShortType;

	for (int i = 0; i < SHORT_TYPE_COUNT; i++)
	{	
		men->tabButtonShortTypes[i]->mTapped = false;
	}
	men->tabButtonShortTypes[app->mProfile->mShortType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shorttype2_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShortType  = 1;
	app->mPlayer->mShortType = app->mProfile->mShortType;

	for (int i = 0; i < SHORT_TYPE_COUNT; i++)
	{	
		men->tabButtonShortTypes[i]->mTapped = false;
	}
	men->tabButtonShortTypes[app->mProfile->mShortType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shorttype3_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShortType  = 2;
	app->mPlayer->mShortType = app->mProfile->mShortType;

	for (int i = 0; i < SHORT_TYPE_COUNT; i++)
	{	
		men->tabButtonShortTypes[i]->mTapped = false;
	}
	men->tabButtonShortTypes[app->mProfile->mShortType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shorttype4_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShortType  = 3;
	app->mPlayer->mShortType = app->mProfile->mShortType;

	for (int i = 0; i < SHORT_TYPE_COUNT; i++)
	{	
		men->tabButtonShortTypes[i]->mTapped = false;
	}
	men->tabButtonShortTypes[app->mProfile->mShortType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shirttype1_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShirtType  = 0;
	app->mPlayer->mShirtType = app->mProfile->mShirtType;

	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{	
		men->tabButtonShirtTypes[i]->mTapped = false;
	}
	men->tabButtonShirtTypes[app->mProfile->mShirtType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shirttype2_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShirtType  = 1;
	app->mPlayer->mShirtType = app->mProfile->mShirtType;

	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{	
		men->tabButtonShirtTypes[i]->mTapped = false;
	}
	men->tabButtonShirtTypes[app->mProfile->mShirtType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shirttype3_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShirtType  = 2;
	app->mPlayer->mShirtType = app->mProfile->mShirtType;

	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{	
		men->tabButtonShirtTypes[i]->mTapped = false;
	}
	men->tabButtonShirtTypes[app->mProfile->mShirtType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shirttype4_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShirtType  = 3;
	app->mPlayer->mShirtType = app->mProfile->mShirtType;

	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{	
		men->tabButtonShirtTypes[i]->mTapped = false;
	}
	men->tabButtonShirtTypes[app->mProfile->mShirtType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shirttype5_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShirtType  = 4;
	app->mPlayer->mShirtType = app->mProfile->mShirtType;

	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{	
		men->tabButtonShirtTypes[i]->mTapped = false;
	}
	men->tabButtonShirtTypes[app->mProfile->mShirtType]->mTapped = true;
	app->mProfile->saveProfile();
}

void shirttype6_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	app->mProfile->mShirtType  = 5;
	app->mPlayer->mShirtType = app->mProfile->mShirtType;

	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{	
		men->tabButtonShirtTypes[i]->mTapped = false;
	}
	men->tabButtonShirtTypes[app->mProfile->mShirtType]->mTapped = true;
	app->mProfile->saveProfile();
}

void nextCountry_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	int countryindex  = flags::getCountryIndex(app->mProfile->mCountry);
	countryindex ++;
	app->mProfile->mCountry = flags::getCountry(countryindex);
	

	std::stringstream sflagpath;
	sflagpath << "assets/flagtextures/";
	sflagpath << app->mProfile->mCountry;
	sflagpath << ".bmp";

	texture* text = fileManager::loadTexture(sflagpath.str().c_str(), false);		
	men->imageCountry->setTexture(0, text);

	checkcountrybuttonsenable();
}

void preCountry_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	int countryindex  = flags::getCountryIndex(app->mProfile->mCountry);
	countryindex --;
	app->mProfile->mCountry = flags::getCountry(countryindex);
	

	std::stringstream sflagpath;
	sflagpath << "assets/flagtextures/";
	sflagpath << app->mProfile->mCountry;
	sflagpath << ".bmp";

	
	texture* text = fileManager::loadTexture(sflagpath.str().c_str(), false);		
	men->imageCountry->setTexture(0, text);

	checkcountrybuttonsenable();
}

void nextShirtNumber_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	float isnw = 0.2 / renderer::getInstance()->mRatio;

	app->mProfile->mShirtNumber ++;
	app->mPlayer->mShirtNumber = app->mProfile->mShirtNumber;
	std::stringstream ss;
	ss << "assets/gui/images/";
	ss << (app->mProfile->mShirtNumber % 10) ;
	ss << ".png";
	
	texture* text = fileManager::loadTexture(ss.str().c_str(), false);		
	men->imageShirtNumber->setTexture(0, text);

	if (app->mProfile->mShirtNumber >= 10)
	{
		men->imageShirtNumberSecond->mVisible = true;
		men->imageShirtNumber->mLeft = 0.805 - isnw * 0.3;
		men->imageShirtNumber->resize(men->imageShirtNumber->mLeft, men->imageShirtNumber->mTop, men->imageShirtNumber->mWidth, men->imageShirtNumber->mHeight);
	}
	else
	{
		men->imageShirtNumberSecond->mVisible = false;
		men->imageShirtNumber->mLeft = 0.805 - isnw * 0.5;
		men->imageShirtNumber->resize(men->imageShirtNumber->mLeft, men->imageShirtNumber->mTop, men->imageShirtNumber->mWidth, men->imageShirtNumber->mHeight);
	}
	
	app->mNickNameEditTextCheckRequest = 1;
	checkshirtnumberbuttonsenable();

}

void preShirtNumber_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	float isnw = 0.2 / renderer::getInstance()->mRatio;

	app->mProfile->mShirtNumber --;
	app->mPlayer->mShirtNumber = app->mProfile->mShirtNumber;
	std::stringstream ss;
	ss << "assets/gui/images/";
	ss << (app->mProfile->mShirtNumber % 10);
	ss << ".png";
	
	texture* text = fileManager::loadTexture(ss.str().c_str(), false);		
	men->imageShirtNumber->setTexture(0, text);

	if (app->mProfile->mShirtNumber >= 10)
	{
		men->imageShirtNumberSecond->mVisible = true;
		men->imageShirtNumber->mLeft = 0.805 - isnw * 0.3;
		men->imageShirtNumber->resize(men->imageShirtNumber->mLeft, men->imageShirtNumber->mTop, men->imageShirtNumber->mWidth, men->imageShirtNumber->mHeight);
	}
	else
	{
		men->imageShirtNumberSecond->mVisible = false;
		men->imageShirtNumber->mLeft = 0.805 - isnw * 0.5;
		men->imageShirtNumber->resize(men->imageShirtNumber->mLeft, men->imageShirtNumber->mTop, men->imageShirtNumber->mWidth, men->imageShirtNumber->mHeight);
	}
	app->mNickNameEditTextCheckRequest = 1;
	checkshirtnumberbuttonsenable();
}

void updatecursor(float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	float width = ((0.0375f * (float)men->mHeight)) / (float)men->mWidth;
	float left = men->imageColorPick->mLeft - width * 0.5f + u * men->imageColorPick->mWidth;
	float top = men->imageColorPick->mTop  - 0.0375f * 0.5f + v * men->imageColorPick->mHeight;

	men->imageColorPickSign->resize(left,top,width,0.0375f);
}

void setinitialcursor(int x, int y)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	float u = (float)x / (float)(men->interfaceColorPick->width - 1);
	float v = (float)y / (float)(men->interfaceColorPick->height - 1);
	updatecursor(u, v);
}


void colorpick_up(float dx, float dy, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	app->mGui->refreshPictureTexture();

	app->mProfile->saveProfile();
}

void colorpick_move(float dx, float dy, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (u < 0.0f)
		u = 0.0f;
	else if (u > 1.0f)
		u = 1.0f;

	if (v < 0.0f)
		v = 0.0f;
	else if (v > 1.0f)
		v = 1.0f;

	int x = u * (men->interfaceColorPick->width - 1);
	int y = v * (men->interfaceColorPick->height - 1);

	int r,g,b,a;

	men->interfaceColorPick->getPixelColor(x, y, &r, &g, &b, &a);

	if (men->mCurrentColorType == PrimaryShirtColor)
	{
		app->mProfile->mPriShirtColorAdress.x = x;
		app->mProfile->mPriShirtColorAdress.y = y;
		app->mProfile->mPriShirtColor.set(r,g,b);
	}
	else if (men->mCurrentColorType == SecondaryShirtColor)
	{
		app->mProfile->mSecShirtColorAdress.x = x;
		app->mProfile->mSecShirtColorAdress.y = y;
		app->mProfile->mSecShirtColor.set(r,g,b);
	}
	else if (men->mCurrentColorType == TextColor)
	{
		app->mProfile->mThiShirtColorAdress.x = x;
		app->mProfile->mThiShirtColorAdress.y = y;
		app->mProfile->mThiShirtColor.set(r,g,b);
	}
	else if (men->mCurrentColorType == PrimaryShortColor)
	{
		app->mProfile->mPriShortColorAdress.x = x;
		app->mProfile->mPriShortColorAdress.y = y;
		app->mProfile->mPriShortColor.set(r,g,b);
	}
	else if (men->mCurrentColorType == SecondaryShortColor)
	{
		app->mProfile->mSecShortColorAdress.x = x;
		app->mProfile->mSecShortColorAdress.y = y;
		app->mProfile->mSecShortColor.set(r,g,b);
	}
	else if (men->mCurrentColorType == PrimarySockColor)
	{
		app->mProfile->mPriSockColorAdress.x = x;
		app->mProfile->mPriSockColorAdress.y = y;
		app->mProfile->mPriSockColor.set(r,g,b);
	}
	else if (men->mCurrentColorType == SecondarySockColor)
	{
		app->mProfile->mSecSockColorAdress.x = x;
		app->mProfile->mSecSockColorAdress.y = y;
		app->mProfile->mSecSockColor.set(r,g,b);
	}
	else if (men->mCurrentColorType == HairColor)
	{
		app->mProfile->mHairColorAdress.x = x;
		app->mProfile->mHairColorAdress.y = y;
		app->mProfile->mHairColor.set(r,g,b);
	}

	

	app->mPlayer->getPropertiesFromProfile();
	updatecursor(u,v);

}

void hairtype_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonHairType->mTapped = true;
	men->buttonHairColor->mTapped = false;
	men->buttonSkinType->mTapped = false;
	men->buttonCountry->mTapped = false;
	
	men->panelRightBack->mVisible = true;

	for (int i = 0; i < HAIR_TYPE_COUNT; i++)
	{
		men->tabButtonHairTypes[i]->mVisible = true;		
		men->tabButtonHairTypes[i]->mTapped = false;
	}
	men->tabButtonHairTypes[app->mProfile->mHairType]->mTapped = true;
}

void hair_tapped(float x, float y, float u, float v)
{
	hairtype_tapped(x, y, u, v, true);
}

void skintype_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonHairType->mTapped = false;
	men->buttonHairColor->mTapped = false;
	men->buttonSkinType->mTapped = true;
	men->buttonCountry->mTapped = false;

	men->panelRightBack->mVisible = true;

	for (int i = 0; i < SKIN_TYPE_COUNT; i++)
	{
		men->tabButtonSkinTypes[i]->mVisible = true;		
		men->tabButtonSkinTypes[i]->mTapped = false;
	}
	men->tabButtonSkinTypes[app->mProfile->mSkinType]->mTapped = true;
}

void socktype_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonSockType->mTapped = true;
	men->buttonSockPriColor->mTapped = false;
	men->buttonSockSecColor->mTapped = false;

	men->panelRightBack->mVisible = true;

	for (int i = 0; i < SOCK_TYPE_COUNT; i++)
	{
		men->tabButtonSockTypes[i]->mVisible = true;		
		men->tabButtonSockTypes[i]->mTapped = false;
	}
	men->tabButtonSockTypes[app->mProfile->mSockType]->mTapped = true;
}

void sockty_tapped(float x, float y, float u, float v)
{
	socktype_tapped(x, y, u, v, true);
}

void shorttype_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonShortType->mTapped = true;
	men->buttonShortPriColor->mTapped = false;
	men->buttonShortSecColor->mTapped = false;

	men->panelRightBack->mVisible = true;

	for (int i = 0; i < SHORT_TYPE_COUNT; i++)
	{
		men->tabButtonShortTypes[i]->mVisible = true;		
		men->tabButtonShortTypes[i]->mTapped = false;
	}
	men->tabButtonShortTypes[app->mProfile->mShortType]->mTapped = true;
}

void shortty_tapped(float x, float y, float u, float v)
{
	shorttype_tapped(x, y, u, v, true);
}

void offensiveskills_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonOffensiveSkills->mTapped = true;
	men->buttonDefensiveSkills->mTapped = false;
	men->buttonShoeType->mTapped = false;
	men->buttonBallType->mTapped = false;

	men->panelBack->mVisible = true;
	men->labelShootPower->mVisible = true;
	men->labelSwerve->mVisible = true;
	men->labelPokerFace->mVisible = true;
	men->stepProgressBarShootPower->mVisible = true;
	men->stepProgressBarSwerve->mVisible = true;
	men->stepProgressBarPokerFace->mVisible = true;
	men->buttonShootPowerUp->mVisible = true;
	men->buttonSwerveUp->mVisible = true;
	men->buttonPokerFaceUp->mVisible = true;
	men->imageGoldShootPowerUp->mVisible = true;
	men->imageGoldSwerveUp->mVisible = true;
	men->imageGoldPokerFaceUp->mVisible = true;
	men->labelGoldShootPowerUp->mVisible = true;
	men->labelGoldSwerveUp->mVisible = true;
	men->labelGoldPokerFaceUp->mVisible = true;
	men->labelNextShootPowerUp->mVisible = true;
	men->labelNextSwerveUp->mVisible = true;
	men->labelNextPokerFaceUp->mVisible = true;
	men->imageNextShootPowerUp->mVisible = true;
	men->imageNextSwerveUp->mVisible = true;
	men->imageNextPokerFaceUp->mVisible = true;
	
	men->mUpgradeType = 0;

	refreshSkillUpgradeComponents();

}

void offensivesk_tapped(float x, float y, float u, float v)
{
	offensiveskills_tapped(x, y, u, v, true);
}

void defensiveskills_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonOffensiveSkills->mTapped = false;
	men->buttonDefensiveSkills->mTapped = true;
	men->buttonShoeType->mTapped = false;
	men->buttonBallType->mTapped = false;

	men->panelBack->mVisible = true;
	men->labelShootPower->mVisible = true;
	men->labelSwerve->mVisible = true;
	men->labelPokerFace->mVisible = true;
	men->stepProgressBarShootPower->mVisible = true;
	men->stepProgressBarSwerve->mVisible = true;
	men->stepProgressBarPokerFace->mVisible = true;
	men->buttonShootPowerUp->mVisible = true;
	men->buttonSwerveUp->mVisible = true;
	men->buttonPokerFaceUp->mVisible = true;
	men->imageGoldShootPowerUp->mVisible = true;
	men->imageGoldSwerveUp->mVisible = true;
	men->imageGoldPokerFaceUp->mVisible = true;
	men->labelGoldShootPowerUp->mVisible = true;
	men->labelGoldSwerveUp->mVisible = true;
	men->labelGoldPokerFaceUp->mVisible = true;
	men->labelNextShootPowerUp->mVisible = true;
	men->labelNextSwerveUp->mVisible = true;
	men->labelNextPokerFaceUp->mVisible = true;
	men->imageNextShootPowerUp->mVisible = true;
	men->imageNextSwerveUp->mVisible = true;
	men->imageNextPokerFaceUp->mVisible = true;
	
	men->mUpgradeType = 1;

	refreshSkillUpgradeComponents();
}



void shoetype_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonOffensiveSkills->mTapped = false;
	men->buttonDefensiveSkills->mTapped = false;
	men->buttonShoeType->mTapped = true;
	men->buttonBallType->mTapped = false;

	men->panelRightBack->mVisible = true;
	for (int i = 0; i < SHOE_TYPE_COUNT; i++)
	{
		men->tabButtonShoeTypes[i]->mVisible = true;	
		men->labelShoeTypes[i]->mVisible = true;	
		men->tabButtonShoeTypes[i]->mTapped = false;
		
		if (app->mProfile->mUnlockedShoes[i] == 0)
		{
			men->buttonUnlockShoeTypes[i]->mVisible = true;	
			men->labelGoldShoeTypes[i]->mVisible = true;	
			men->imageGoldShoeTypes[i]->mVisible = true;	
		}
	}
	men->tabButtonShoeTypes[app->mProfile->mShoeType]->mTapped = true;
	
	men->mUpgradeType = 2;

}

void balltype_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonOffensiveSkills->mTapped = false;
	men->buttonDefensiveSkills->mTapped = false;
	men->buttonShoeType->mTapped = false;
	men->buttonBallType->mTapped = true;

	men->panelRightBack->mVisible = true;
	for (int i = 0; i < BALL_TYPE_COUNT; i++)
	{
		men->tabButtonBallTypes[i]->mVisible = true;	
		men->labelBallTypes[i]->mVisible = true;	
		men->tabButtonBallTypes[i]->mTapped = false;
		
		if (app->mProfile->mUnlockedBalls[i] == 0)
		{
			men->buttonUnlockBallTypes[i]->mVisible = true;	
			men->labelGoldBallTypes[i]->mVisible = true;	
			men->imageGoldBallTypes[i]->mVisible = true;	
		}
	}
	men->tabButtonBallTypes[app->mProfile->mBallType]->mTapped = true;

	men->mUpgradeType = 3;
}

void notenoughback_click(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (men->mUpgradeType == 0)
		offensiveskills_tapped( x,  y,  u,  v, true);
	else if (men->mUpgradeType == 1)
		defensiveskills_tapped( x,  y,  u,  v);
	else if (men->mUpgradeType == 2)
		shoetype_tapped( x,  y,  u,  v);
	else if (men->mUpgradeType == 3)
		balltype_tapped( x,  y,  u,  v);
		
}

void notenoughback_buy(float x, float y, float u, float v)
{
	engine::getInstance()->mSoundManager->playSound(0);

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::StoreMenu);
}
	

void shirttype_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonShirtType->mTapped = true;
	men->buttonShirtPriColor->mTapped = false;
	men->buttonShirtSecColor->mTapped = false;
	men->buttonShirtTextColor->mTapped = false;
	men->buttonShirtText->mTapped = false;

	men->panelRightBack->mVisible = true;

	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{
		men->tabButtonShirtTypes[i]->mVisible = true;		
		men->tabButtonShirtTypes[i]->mTapped = false;
	}
	men->tabButtonShirtTypes[app->mProfile->mShirtType]->mTapped = true;
}

void shirtty_tapped(float x, float y, float u, float v)
{
	shirttype_tapped(x, y, u, v, true);
}

void haircolor_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonHairType->mTapped = false;
	men->buttonHairColor->mTapped = true;
	men->buttonSkinType->mTapped = false;
	men->buttonCountry->mTapped = false;

	men->panelRightBack->mVisible = true;

	men->mCurrentColorType = HairColor;
	setinitialcursor(app->mProfile->mHairColorAdress.x, app->mProfile->mHairColorAdress.y);

	men->imageColorPick->mVisible = true;
	men->imageColorPickSign->mVisible = true;

}

void country_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonHairType->mTapped = false;
	men->buttonHairColor->mTapped = false;
	men->buttonSkinType->mTapped = false;
	men->buttonCountry->mTapped = true;

	men->panelRightBack->mVisible = true;

	men->buttonCountryNext->mVisible = true;
	men->buttonCountryPre->mVisible = true;
	men->imageCountry->mVisible = true;

	app->mTeamNameEditTextVisibilityRequest = 1;

	checkcountrybuttonsenable();

}

void sockpricolor_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonSockType->mTapped = false;
	men->buttonSockPriColor->mTapped = true;
	men->buttonSockSecColor->mTapped = false;

	men->panelRightBack->mVisible = true;

	men->mCurrentColorType = PrimarySockColor;
	setinitialcursor(app->mProfile->mPriSockColorAdress.x, app->mProfile->mPriSockColorAdress.y);

	men->imageColorPick->mVisible = true;
	men->imageColorPickSign->mVisible = true;

}


void sockseccolor_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonSockType->mTapped = false;
	men->buttonSockPriColor->mTapped = false;
	men->buttonSockSecColor->mTapped = true;
	
	men->panelRightBack->mVisible = true;

	men->mCurrentColorType = SecondarySockColor;
	setinitialcursor(app->mProfile->mSecSockColorAdress.x, app->mProfile->mSecSockColorAdress.y);

	men->imageColorPick->mVisible = true;
	men->imageColorPickSign->mVisible = true;
	
}

void shortpricolor_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonShortType->mTapped = false;
	men->buttonShortPriColor->mTapped = true;
	men->buttonShortSecColor->mTapped = false;


	men->panelRightBack->mVisible = true;

	men->mCurrentColorType = PrimaryShortColor;
	setinitialcursor(app->mProfile->mPriShortColorAdress.x, app->mProfile->mPriShortColorAdress.y);

	men->imageColorPick->mVisible = true;
	men->imageColorPickSign->mVisible = true;

}


void shortseccolor_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonShortType->mTapped = false;
	men->buttonShortPriColor->mTapped = false;
	men->buttonShortSecColor->mTapped = true;
	
	men->panelRightBack->mVisible = true;


	men->mCurrentColorType = SecondaryShortColor;
	setinitialcursor(app->mProfile->mSecShortColorAdress.x, app->mProfile->mSecShortColorAdress.y);

	men->imageColorPick->mVisible = true;
	men->imageColorPickSign->mVisible = true;
	
}

void shirtpricolor_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonShirtType->mTapped = false;
	men->buttonShirtPriColor->mTapped = true;
	men->buttonShirtSecColor->mTapped = false;
	men->buttonShirtTextColor->mTapped = false;
	men->buttonShirtText->mTapped = false;

	men->panelRightBack->mVisible = true;

	men->mCurrentColorType = PrimaryShirtColor;
	setinitialcursor(app->mProfile->mPriShirtColorAdress.x, app->mProfile->mPriShirtColorAdress.y);

	men->imageColorPick->mVisible = true;
	men->imageColorPickSign->mVisible = true;
	
}


void shirtseccolor_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonShirtType->mTapped = false;
	men->buttonShirtPriColor->mTapped = false;
	men->buttonShirtSecColor->mTapped = true;
	men->buttonShirtTextColor->mTapped = false;
	men->buttonShirtText->mTapped = false;

	men->panelRightBack->mVisible = true;

	men->mCurrentColorType = SecondaryShirtColor;
	setinitialcursor(app->mProfile->mSecShirtColorAdress.x, app->mProfile->mSecShirtColorAdress.y);

	men->imageColorPick->mVisible = true;
	men->imageColorPickSign->mVisible = true;

}


void shirttext_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();

	men->buttonShirtType->mTapped = false;
	men->buttonShirtPriColor->mTapped = false;
	men->buttonShirtSecColor->mTapped = false;
	men->buttonShirtTextColor->mTapped = false;
	men->buttonShirtText->mTapped = true;

	men->panelRightBack->mVisible = true;

	app->mNickNameEditTextVisibilityRequest = 1;
	men->buttonShirtNumberNext->mVisible = true;
	men->buttonShirtNumberPre->mVisible = true;
	men->imageShirtNumber->mVisible = true;
	if (app->mProfile->mShirtNumber >= 10)
	{
		men->imageShirtNumberSecond->mVisible = true;
	}


	checkshirtnumberbuttonsenable();
}

void shirttextcolor_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	
	untabsubcomponents();
	
	men->buttonShirtType->mTapped = false;
	men->buttonShirtPriColor->mTapped = false;
	men->buttonShirtSecColor->mTapped = false;
	men->buttonShirtTextColor->mTapped = true;
	men->buttonShirtText->mTapped = false;

	men->panelRightBack->mVisible = true;

	men->mCurrentColorType = TextColor;
	setinitialcursor(app->mProfile->mThiShirtColorAdress.x, app->mProfile->mThiShirtColorAdress.y);

	men->imageColorPick->mVisible = true;
	men->imageColorPickSign->mVisible = true;
	
}

void skills_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));
	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();
	untabdowncomponents();
	
	men->buttonSkills->mTapped = true;
	men->buttonShirt->mTapped = false;
	men->buttonHead->mTapped = false;
	men->buttonShort->mTapped = false;
	men->buttonSock->mTapped = false;

	men->buttonOffensiveSkills->mVisible = true;
	men->buttonDefensiveSkills->mVisible = true;
	men->buttonShoeType->mVisible = true;
	men->buttonBallType->mVisible = true;


	offensiveskills_tapped(x, y, u, v, false);
}

void skil_tapped(float x, float y, float u, float v)
{
	skills_tapped(0,0,0,0,true);
}

void shirt_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();
	untabdowncomponents();

	men->buttonSkills->mTapped = false;
	men->buttonShirt->mTapped = true;
	men->buttonHead->mTapped = false;
	men->buttonShort->mTapped = false;
	men->buttonSock->mTapped = false;

	men->buttonShirtType->mVisible = true;
	men->buttonShirtPriColor->mVisible = true;
	men->buttonShirtSecColor->mVisible = true;
	men->buttonShirtTextColor->mVisible = true;
	men->buttonShirtText->mVisible = true;

	shirttype_tapped(x, y, u, v, false);
}

void head_tapped(float x, float y, float u, float v, bool playSound)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (playSound)
	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();
	untabdowncomponents();

	men->buttonSkills->mTapped = false;
	men->buttonShirt->mTapped = false;
	men->buttonHead->mTapped = true;
	men->buttonShort->mTapped = false;
	men->buttonSock->mTapped = false;

	men->buttonHairType->mVisible = true;
	men->buttonHairColor->mVisible = true;
	men->buttonSkinType->mVisible = true;
	men->buttonCountry->mVisible = true;

	hairtype_tapped(x, y, u, v, false);

}

void he_tapped(float x, float y, float u, float v)
{
	head_tapped(x,y,u,v,true);
}

void short_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();
	untabdowncomponents();

	men->buttonSkills->mTapped = false;
	men->buttonShirt->mTapped = false;
	men->buttonHead->mTapped = false;
	men->buttonShort->mTapped = true;
	men->buttonSock->mTapped = false;

	men->buttonShortType->mVisible = true;
	men->buttonShortPriColor->mVisible = true;
	men->buttonShortSecColor->mVisible = true;


	shorttype_tapped(x, y, u, v,false);
	
	
}

void sock_tapped(float x, float y, float u, float v)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	untabsubcomponents();
	untabdowncomponents();

	men->buttonSkills->mTapped = false;
	men->buttonShirt->mTapped = false;
	men->buttonHead->mTapped = false;
	men->buttonShort->mTapped = false;
	men->buttonSock->mTapped = true;

	men->buttonSockType->mVisible = true;
	men->buttonSockPriColor->mVisible = true;
	men->buttonSockSecColor->mVisible = true;


	socktype_tapped(x, y, u, v, false);
}



profileMenu::profileMenu(int w, int h):
	baseMenu(w, h)
{

}

void profileMenu::createComponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	flags::init();

	interfaceColorPick = new bitmapInterface;
	interfaceColorPick->load("assets/gui/images/colorpick.png");

	float h = 0.5f;
	float w = ((h * (float)mHeight) * 1.0f) / (float)mWidth;

	float pHei = 0.09f;
	float wid = (pHei / renderer::getInstance()->mRatio ) * 1.5f ;
	buttonBack = createButton(pHei, 1.5f, wid * 0.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonBack->setIconTextureName("assets/gui/images/back.png", 0.8, 0.0);
	buttonBack->mClick = profilemenuback_click;

	float categoryaspect = 1.8f;
	float wid2 = ((pHei - 0.005) / renderer::getInstance()->mRatio ) * categoryaspect ;

	panelBack = createPanel(0.5, 1.8, 0.5, 0.5, 0.1);

	panelRightBack = new panel(0.62f, 0.095f, 0.37f , 0.75f, 0.1);
	engine::getInstance()->mGuiManager->addComponent(panelRightBack);


	std::stringstream spow;
	spow << "Shoot Power : ";
	spow << app->mProfile->mShotPowerStars;
	labelShootPower = createLabel(mFont,0.5, 0.3, spow.str());
	labelShootPower->mLeft = panelBack->mLeft + 0.05;
	std::stringstream sswe;
	sswe << "Swerve : ";
	sswe << app->mProfile->mSwerveStars;
	labelSwerve = createLabel(mFont,0.5, 0.46,sswe.str());
	labelSwerve->mLeft = panelBack->mLeft + 0.05;
	std::stringstream spok;
	spok << "Poker Face : ";
	spok << app->mProfile->mPokerFaceStars;
	labelPokerFace = createLabel(mFont,0.5, 0.62,spok.str());
	labelPokerFace->mLeft = panelBack->mLeft + 0.05;

	stepProgressBarShootPower = createStepProgressBar(0.05, 0.7, 0.5, 0.36,0.08);
	stepProgressBarShootPower->mLeft = panelBack->mLeft + 0.05;
	stepProgressBarShootPower->setMax(10);
	stepProgressBarShootPower->setValue(app->mProfile->mShotPowerStars);

	stepProgressBarSwerve = createStepProgressBar(0.06, 0.58, 0.5, 0.52, 0.08);
	stepProgressBarSwerve->mLeft = panelBack->mLeft + 0.05;
	stepProgressBarSwerve->setMax(10);
	stepProgressBarSwerve->setValue(app->mProfile->mSwerveStars);

	stepProgressBarPokerFace = createStepProgressBar(0.05, 0.7, 0.5, 0.68, 0.08);
	stepProgressBarPokerFace->mLeft = panelBack->mLeft + 0.05;
	stepProgressBarPokerFace->setMax(10);
	stepProgressBarPokerFace->setValue(app->mProfile->mPokerFaceStars);

	buttonShootPowerUp = createButton(0.09, 1.0, stepProgressBarPokerFace->mLeft + stepProgressBarPokerFace->mWidth * 15.0f , 0.36f, 0.08, "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonShootPowerUp->setIconTextureName("assets/gui/images/plus.png", 0.7, 0.0);
	buttonShootPowerUp->mClick = shootpowerup_click;


	buttonSwerveUp = createButton(0.09, 1.0, stepProgressBarPokerFace->mLeft + stepProgressBarPokerFace->mWidth * 15.0f, 0.52f, 0.08, "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonSwerveUp->setIconTextureName("assets/gui/images/plus.png", 0.7, 0.0);
	buttonSwerveUp->mClick = swerveup_click;

	buttonPokerFaceUp = createButton(0.09, 1.0, stepProgressBarPokerFace->mLeft + stepProgressBarPokerFace->mWidth * 15.0f, 0.68f, 0.08, "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonPokerFaceUp->setIconTextureName("assets/gui/images/plus.png", 0.7, 0.0);
	buttonPokerFaceUp->mClick = pokerfaceup_click;

	imageGoldShootPowerUp = createImage(0.05, 1.0, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 3.0f,  0.355f, 0.08, "assets/gui/images/gold.png");
	imageGoldSwerveUp = createImage(0.05, 1.0, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 3.0f,  0.515f, 0.08, "assets/gui/images/gold.png");
	imageGoldPokerFaceUp = createImage(0.05, 1.0, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 3.0f,  0.675f, 0.08, "assets/gui/images/gold.png");


	labelGoldShootPowerUp = createLabel(mFont, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 2.0, 0.355, "100000");
	labelGoldShootPowerUp->setTextColor(1.0, 0.86, 0.54, 1.0);

	labelGoldSwerveUp = createLabel(mFont, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 2.0, 0.515, "100000");
	labelGoldSwerveUp->setTextColor(1.0, 0.86, 0.54, 1.0);

	labelGoldPokerFaceUp = createLabel(mFont, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 2.0, 0.675, "100000");
	labelGoldPokerFaceUp->setTextColor(1.0, 0.86, 0.54, 1.0);

	labelNextShootPowerUp = createLabel(mFont, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 0.5, 0.29, "5      6");
	labelNextSwerveUp = createLabel(mFont, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 0.5, 0.45, "5      6");
	labelNextPokerFaceUp = createLabel(mFont, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 0.5, 0.61, "6      6");

	imageNextShootPowerUp = createColoredImage(0.03, 1.4, stepProgressBarPokerFace->mLeft + stepProgressBarPokerFace->mWidth * 15.0f,  0.29f, 0.08, "assets/gui/images/right.png");
	imageNextShootPowerUp->setColor(vec4(1.0,1.25,0.5,1.0));
	imageNextSwerveUp = createColoredImage(0.03, 1.4, stepProgressBarPokerFace->mLeft + stepProgressBarPokerFace->mWidth * 15.0f,  0.45f, 0.08, "assets/gui/images/right.png");
	imageNextSwerveUp->setColor(vec4(1.0,1.25,0.5,1.0));
	imageNextPokerFaceUp = createColoredImage(0.03, 1.4, stepProgressBarPokerFace->mLeft + stepProgressBarPokerFace->mWidth * 15.0f,  0.61f, 0.08, "assets/gui/images/right.png");
	imageNextPokerFaceUp->setColor(vec4(1.0,1.25,0.5,1.0));

	std::vector<std::string> texts;
	texts.push_back("You don't have enough gold for this upgrade.");
	texts.push_back("Would you like to purchase some gold?");
	labelNotEnough = createLabel(mFont, 0.5, 0.45, texts);
	

	buttonNotEnoughBack = createButton(0.09, 1.8,  panelBack->mLeft + 0.3 * panelBack->mWidth, 0.66f, 0.08, "assets/gui/images/mbutton.png", "assets/gui/images/mbuttondown.png");
	buttonNotEnoughBack->mText = "No";
	buttonNotEnoughBack->mClick = notenoughback_click;
	buttonNotEnoughBuy = createButton(0.09, 1.8,  panelBack->mLeft + panelBack->mWidth - 0.3 * panelBack->mWidth, 0.66f, 0.08, "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonNotEnoughBuy->mText = "Yes";
	buttonNotEnoughBuy->mClick = notenoughback_buy;

	refreshSkillUpgradeComponents();

	if (renderer::getInstance()->mRatio < 1.499f )
	{
		float bbwid = (0.09f / renderer::getInstance()->mRatio ) * 1.6f ;

		buttonHead = createTapButton(pHei - 0.005, categoryaspect, bbwid + wid2 * 1.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonHead->setIconTextureName("assets/gui/images/head.png", 0.8, 0.0);
		buttonHead->mTouchDown = he_tapped;

		buttonShirt = createTapButton(pHei - 0.005, categoryaspect, bbwid + wid2 * 2.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonShirt->setIconTextureName("assets/gui/images/shirt.png", 0.8, 0.0);
		buttonShirt->mTouchDown = shirt_tapped;

		buttonShort = createTapButton(pHei - 0.005, categoryaspect, bbwid + wid2 * 3.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonShort->setIconTextureName("assets/gui/images/short.png", 0.8, 0.0);
		buttonShort->mTouchDown = short_tapped;

		buttonSock = createTapButton(pHei - 0.005, categoryaspect, bbwid + wid2 * 4.5f , pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonSock->setIconTextureName("assets/gui/images/sock.png", 0.8, 0.0);
		buttonSock->mTouchDown = sock_tapped;

		buttonSkills = createTapButton(pHei - 0.005, categoryaspect, bbwid + wid2 * 0.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonSkills->setIconTextureName("assets/gui/images/skills.png", 0.8, 0.0);
		buttonSkills->mTouchDown = skil_tapped;
	}
	else
	{
		buttonShirt = createTapButton(pHei - 0.005, categoryaspect, 0.5 - wid2 * 0.0f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonShirt->setIconTextureName("assets/gui/images/shirt.png", 0.8, 0.0);
		buttonShirt->mTouchDown = shirt_tapped;

		buttonShort = createTapButton(pHei - 0.005, categoryaspect, 0.5 + wid2 * 1.0f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonShort->setIconTextureName("assets/gui/images/short.png", 0.8, 0.0);
		buttonShort->mTouchDown = short_tapped;

		buttonHead = createTapButton(pHei - 0.005, categoryaspect, 0.5 - wid2 * 1.0f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonHead->setIconTextureName("assets/gui/images/head.png", 0.8, 0.0);
		buttonHead->mTouchDown = he_tapped;


		buttonSock = createTapButton(pHei - 0.005, categoryaspect, 0.5 + wid2 * 2.0f , pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonSock->setIconTextureName("assets/gui/images/sock.png", 0.8, 0.0);
		buttonSock->mTouchDown = sock_tapped;

		buttonSkills = createTapButton(pHei - 0.005, categoryaspect, 0.5 - wid2 * 2.0f ,  pHei * 0.5, 0.07f,  "assets/gui/images/pbutton.png", "assets/gui/images/pbuttondown.png");
		buttonSkills->setIconTextureName("assets/gui/images/skills.png", 0.8, 0.0);
		buttonSkills->mTouchDown = skil_tapped;
	}

	float hofm = 0.15f;

	float aspect = (renderer::getInstance()->mRatio * 0.16f) / hofm;



	buttonShirtType = createTapButton(hofm, aspect, 0.08 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShirtType->mFont = mSmallFont;
	buttonShirtType->setIconTextureName("assets/gui/images/type.png", 0.5, -0.03);
	buttonShirtType->mText = "Shirt Type";
	buttonShirtType->mTouchDown = shirtty_tapped;
	buttonShirtType->mVerticalTextOffset = hofm * 0.265f;

	buttonShirtPriColor = createTapButton(hofm, aspect, 0.24 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShirtPriColor->mFont = mSmallFont;
	buttonShirtPriColor->setIconTextureName("assets/gui/images/paint.png", 0.4, -0.03);
	buttonShirtPriColor->mText = "Primary Color";
	buttonShirtPriColor->mTouchDown = shirtpricolor_tapped;
	buttonShirtPriColor->mVerticalTextOffset = hofm * 0.265f;

	buttonShirtSecColor = createTapButton(hofm, aspect, 0.4 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShirtSecColor->mFont = mSmallFont;
	buttonShirtSecColor->setIconTextureName("assets/gui/images/paint.png", 0.4, -0.03);
	buttonShirtSecColor->mText = "Secondary Color";
	buttonShirtSecColor->mTouchDown = shirtseccolor_tapped;
	buttonShirtSecColor->mVerticalTextOffset = hofm * 0.265f;

	buttonShirtText = createTapButton(hofm, aspect, 0.56 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShirtText->mFont = mSmallFont;
	buttonShirtText->setIconTextureName("assets/gui/images/text.png", 0.6, -0.032);
	buttonShirtText->mText = "Shirt Text";
	buttonShirtText->mTouchDown = shirttext_tapped;
	buttonShirtText->mVerticalTextOffset = hofm * 0.25f;

	buttonShirtTextColor = createTapButton(hofm, aspect, 0.72 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShirtTextColor->mFont = mSmallFont;
	buttonShirtTextColor->setIconTextureName("assets/gui/images/paint.png", 0.4, -0.03);
	buttonShirtTextColor->mText = "Text Color";
	buttonShirtTextColor->mTouchDown = shirttextcolor_tapped;
	buttonShirtTextColor->mVerticalTextOffset = hofm * 0.25f;

	buttonShortType = createTapButton(hofm, aspect, 0.08 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShortType->mFont = mSmallFont;
	buttonShortType->setIconTextureName("assets/gui/images/type.png", 0.5, -0.03);
	buttonShortType->mText = "Short Type";
	buttonShortType->mTouchDown = shortty_tapped;
	buttonShortType->mVerticalTextOffset = hofm * 0.265f;

	buttonShortPriColor = createTapButton(hofm, aspect, 0.24 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShortPriColor->mFont = mSmallFont;
	buttonShortPriColor->setIconTextureName("assets/gui/images/paint.png", 0.4, -0.03);
	buttonShortPriColor->mText = "Primary Color";
	buttonShortPriColor->mTouchDown = shortpricolor_tapped;
	buttonShortPriColor->mVerticalTextOffset = hofm * 0.265f;

	buttonShortSecColor = createTapButton(hofm, aspect, 0.4 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShortSecColor->mFont = mSmallFont;
	buttonShortSecColor->setIconTextureName("assets/gui/images/paint.png", 0.4, -0.03);
	buttonShortSecColor->mText = "Secondary Color";
	buttonShortSecColor->mTouchDown = shortseccolor_tapped;
	buttonShortSecColor->mVerticalTextOffset = hofm * 0.265f;

	buttonSockType = createTapButton(hofm, aspect, 0.08 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonSockType->mFont = mSmallFont;
	buttonSockType->setIconTextureName("assets/gui/images/type.png", 0.5, -0.03);
	buttonSockType->mText = "Socks Type";
	buttonSockType->mTouchDown = sockty_tapped;
	buttonSockType->mVerticalTextOffset = hofm * 0.265f;

	buttonSockPriColor = createTapButton(hofm, aspect, 0.24 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonSockPriColor->mFont = mSmallFont;
	buttonSockPriColor->setIconTextureName("assets/gui/images/paint.png", 0.4, -0.03);
	buttonSockPriColor->mText = "Primary Color";
	buttonSockPriColor->mTouchDown = sockpricolor_tapped;
	buttonSockPriColor->mVerticalTextOffset = hofm * 0.265f;

	buttonSockSecColor = createTapButton(hofm, aspect, 0.4 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonSockSecColor->mFont = mSmallFont;
	buttonSockSecColor->setIconTextureName("assets/gui/images/paint.png", 0.4, -0.03);
	buttonSockSecColor->mText = "Secondary Color";
	buttonSockSecColor->mTouchDown = sockseccolor_tapped;
	buttonSockSecColor->mVerticalTextOffset = hofm * 0.265f;


	buttonHairType = createTapButton(hofm, aspect, 0.08 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonHairType->mFont = mSmallFont;
	buttonHairType->setIconTextureName("assets/gui/images/type.png", 0.5, -0.03);
	buttonHairType->mText = "Hair Type";
	buttonHairType->mTouchDown = hair_tapped;
	buttonHairType->mVerticalTextOffset = hofm * 0.265f;

	buttonHairColor = createTapButton(hofm, aspect, 0.24 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonHairColor->mFont = mSmallFont;
	buttonHairColor->setIconTextureName("assets/gui/images/paint.png", 0.4, -0.03);
	buttonHairColor->mText = "Hair Color";
	buttonHairColor->mTouchDown = haircolor_tapped;
	buttonHairColor->mVerticalTextOffset = hofm * 0.265f;

	buttonSkinType = createTapButton(hofm, aspect, 0.4 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonSkinType->mFont = mSmallFont;
	buttonSkinType->setIconTextureName("assets/gui/images/type.png", 0.5, -0.03);
	buttonSkinType->mText = "Skin Type";
	buttonSkinType->mTouchDown = skintype_tapped;
	buttonSkinType->mVerticalTextOffset = hofm * 0.265f;

	buttonCountry = createTapButton(hofm, aspect, 0.56 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonCountry->mFont = mSmallFont;
	buttonCountry->setIconTextureName("assets/gui/images/flag.png", 0.45, -0.03);
	buttonCountry->mText = "Team";
	buttonCountry->mTouchDown = country_tapped;
	buttonCountry->mVerticalTextOffset = hofm * 0.25f;

	buttonOffensiveSkills = createTapButton(hofm, aspect, 0.08 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonOffensiveSkills->mFont = mSmallFont;
	buttonOffensiveSkills->setIconTextureName("assets/gui/images/skills.png", 0.45, -0.03);
	buttonOffensiveSkills->mText = "Offensive Skills";
	buttonOffensiveSkills->mTouchDown = offensivesk_tapped;
	buttonOffensiveSkills->mVerticalTextOffset = hofm * 0.265f;

	buttonDefensiveSkills = createTapButton(hofm, aspect, 0.24 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonDefensiveSkills->mFont = mSmallFont;
	buttonDefensiveSkills->setIconTextureName("assets/gui/images/skills.png", 0.45, -0.03);
	buttonDefensiveSkills->mText = "Defensive Skills";
	buttonDefensiveSkills->mTouchDown = defensiveskills_tapped;
	buttonDefensiveSkills->mVerticalTextOffset = hofm * 0.265f;

	buttonShoeType = createTapButton(hofm, aspect, 0.4 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonShoeType->mFont = mSmallFont;
	buttonShoeType->setIconTextureName("assets/gui/images/shoes.png", 0.6, -0.03);
	buttonShoeType->mText = "Shoes";
	buttonShoeType->mTouchDown = shoetype_tapped;
	buttonShoeType->mVerticalTextOffset = hofm * 0.265f;

	buttonBallType = createTapButton(hofm, aspect, 0.56 , 1.0 - hofm * 0.5, 0.08f,  "assets/gui/images/mbutton.png", "assets/gui/images/pbuttondown.png");
	buttonBallType->mFont = mSmallFont;
	buttonBallType->setIconTextureName("assets/gui/images/ball.png", 0.4, -0.032);
	buttonBallType->mText = "Ball Type";
	buttonBallType->mTouchDown = balltype_tapped;
	buttonBallType->mVerticalTextOffset = hofm * 0.25f;

	
	imageColorPick = createImage(0.3f, 1.5, 0.805 , 0.47, 0.09f,  "assets/gui/images/colorpick.png");
	imageColorPick->mTouchMove = colorpick_move;
	imageColorPick->mTouchDown = colorpick_move;
	imageColorPick->mTouchUp =  colorpick_up;

	imageColorPickSign = createImage(0.0375f, 1.0, 0.8 , 0.4, 0.07f,  "assets/gui/images/picksign.png");


	
	buttonCountryNext = createButton(0.125, 1.0, 0.925 , 0.56, 0.08f,  "assets/gui/images/right.png", "assets/gui/images/rightdown.png", "assets/gui/images/rightdisabled.png");
	buttonCountryNext->mClick = nextCountry_click;
	buttonCountryPre = createButton(0.125, 1.0, 0.685 , 0.56, 0.08f,  "assets/gui/images/left.png", "assets/gui/images/leftdown.png", "assets/gui/images/leftdisabled.png");
	buttonCountryPre->mClick = preCountry_click;


	std::stringstream sflagpath;
	sflagpath << "assets/flagtextures/";
	sflagpath << app->mProfile->mCountry;
	sflagpath << ".bmp";

	imageCountry = createImage(0.092f, 1.33, 0.805 , 0.56, 0.07f, sflagpath.str().c_str());

	buttonShirtNumberNext = createButton(0.125, 1.0, 0.905 , 0.56, 0.08f,  "assets/gui/images/right.png", "assets/gui/images/rightdown.png", "assets/gui/images/rightdisabled.png");
	buttonShirtNumberNext->mClick = nextShirtNumber_click;
	buttonShirtNumberPre = createButton(0.125, 1.0, 0.705 , 0.56, 0.08f,  "assets/gui/images/left.png", "assets/gui/images/leftdown.png", "assets/gui/images/leftdisabled.png");
	buttonShirtNumberPre->mClick = preShirtNumber_click;

	std::stringstream ss;
	ss << "assets/gui/images/";
	ss << (app->mProfile->mShirtNumber % 10);
	ss << ".png";

	float isnw = 0.2 / renderer::getInstance()->mRatio;

	imageShirtNumberSecond = createImage(0.2, 1.0, 0.805 - isnw * 0.2, 0.55, 0.08, "assets/gui/images/1.png");
	
	imageShirtNumber = createImage(0.2, 1.0, 0.805, 0.55, 0.06, ss.str().c_str());
		

	for (int i = 0; i < SHIRT_TYPE_COUNT; i++)
	{
		std::stringstream spath;
		spath << "assets/gui/images/shirt";
		spath << (i + 1);
		spath << ".png";

		std::stringstream spathdown;
		spathdown << "assets/gui/images/shirt";
		spathdown << (i + 1);
		spathdown << "down.png";

		tabButtonShirtTypes[i] = createTapButton(0.11, 1.0, 0.705 + (float)(i % 3) * 0.1f,  0.395 + (float)(i / 3) * 0.15f, 0.08f,  spath.str(), spathdown.str());

		if (i == 0)
			tabButtonShirtTypes[i]->mTouchDown = shirttype1_tapped;
		else if (i == 1)
			tabButtonShirtTypes[i]->mTouchDown = shirttype2_tapped;
		else if (i == 2)
			tabButtonShirtTypes[i]->mTouchDown = shirttype3_tapped;
		else if (i == 3)
			tabButtonShirtTypes[i]->mTouchDown = shirttype4_tapped;
		else if (i == 4)
			tabButtonShirtTypes[i]->mTouchDown = shirttype5_tapped;
		else if (i == 5)
			tabButtonShirtTypes[i]->mTouchDown = shirttype6_tapped;

	}

	for (int i = 0; i < SHORT_TYPE_COUNT; i++)
	{
		std::stringstream spath;
		spath << "assets/gui/images/short";
		spath << (i + 1);
		spath << ".png";

		std::stringstream spathdown;
		spathdown << "assets/gui/images/short";
		spathdown << (i + 1);
		spathdown << "down.png";

		tabButtonShortTypes[i] = createTapButton(0.11, 1.0, 0.755 + (float)(i % 2) * 0.1f,  0.395 + (float)(i / 2) * 0.15f, 0.08f,  spath.str(), spathdown.str());

		if (i == 0)
			tabButtonShortTypes[i]->mTouchDown = shorttype1_tapped;
		else if (i == 1)
			tabButtonShortTypes[i]->mTouchDown = shorttype2_tapped;
		else if (i == 2)
			tabButtonShortTypes[i]->mTouchDown = shorttype3_tapped;
		else if (i == 3)
			tabButtonShortTypes[i]->mTouchDown = shorttype4_tapped;


	}

	for (int i = 0; i < SOCK_TYPE_COUNT; i++)
	{
		std::stringstream spath;
		spath << "assets/gui/images/sock";
		spath << (i + 1);
		spath << ".png";

		std::stringstream spathdown;
		spathdown << "assets/gui/images/sock";
		spathdown << (i + 1);
		spathdown << "down.png";

		tabButtonSockTypes[i] = createTapButton(0.11, 1.0, 0.755 + (float)(i % 2) * 0.1f,  0.47, 0.08f,  spath.str(), spathdown.str());

		if (i == 0)
			tabButtonSockTypes[i]->mTouchDown = socktype1_tapped;
		else if (i == 1)
			tabButtonSockTypes[i]->mTouchDown = socktype2_tapped;
	}

	for (int i = 0; i < HAIR_TYPE_COUNT; i++)
	{
		std::stringstream spath;
		spath << "assets/gui/images/hair";
		spath << (i + 1);
		spath << ".png";

		std::stringstream spathdown;
		spathdown << "assets/gui/images/hair";
		spathdown << (i + 1);
		spathdown << "down.png";

		tabButtonHairTypes[i] = createTapButton(0.11, 1.0, 0.755 + (float)(i % 2) * 0.1f,  0.395 + (float)(i / 2) * 0.15f, 0.08f,  spath.str(), spathdown.str());

		if (i == 0)
			tabButtonHairTypes[i]->mTouchDown = hairtype1_tapped;
		else if (i == 1)
			tabButtonHairTypes[i]->mTouchDown = hairtype2_tapped;
		else if (i == 2)
			tabButtonHairTypes[i]->mTouchDown = hairtype3_tapped;
		else if (i == 3)
			tabButtonHairTypes[i]->mTouchDown = hairtype4_tapped;


	}

	for (int i = 0; i < SKIN_TYPE_COUNT; i++)
	{
		std::stringstream spath;
		spath << "assets/gui/images/skin";
		spath << (i + 1);
		spath << ".png";

		std::stringstream spathdown;
		spathdown << "assets/gui/images/skin";
		spathdown << (i + 1);
		spathdown << "down.png";

		if (i <= 2)
			tabButtonSkinTypes[i] = createTapButton(0.11, 1.0, 0.705 + (float)(i % 3) * 0.1f,  0.395 + (float)(i / 3) * 0.15f, 0.08f,  spath.str(), spathdown.str());
		else
			tabButtonSkinTypes[i] = createTapButton(0.11, 1.0, 0.755 + (float)(i % 3) * 0.1f,  0.395 + (float)(i / 3) * 0.15f, 0.08f,  spath.str(), spathdown.str());

		if (i == 0)
			tabButtonSkinTypes[i]->mTouchDown = skintype1_tapped;
		else if (i == 1)
			tabButtonSkinTypes[i]->mTouchDown = skintype2_tapped;
		else if (i == 2)
			tabButtonSkinTypes[i]->mTouchDown = skintype3_tapped;
		else if (i == 3)
			tabButtonSkinTypes[i]->mTouchDown = skintype4_tapped;
		else if (i == 4)
			tabButtonSkinTypes[i]->mTouchDown = skintype5_tapped;


	}

	for (int i = 0; i < SHOE_TYPE_COUNT; i++)
	{
		std::stringstream spath;
		spath << "assets/gui/images/shoe";
		spath << (i + 1);
		spath << ".png";

		std::stringstream spathdown;
		spathdown << "assets/gui/images/shoe";
		spathdown << (i + 1);
		spathdown << "down.png";


		
		tabButtonShoeTypes[i] = createTapButton(0.1, 1.0, 0.67 ,  0.19 + (float)(i) * 0.15f, 0.08f,  spath.str(), spathdown.str());

		if (app->mProfile->mUnlockedShoes[i] == 0)
			tabButtonShoeTypes[i]->mEnabled = false;

		if (i == 0)
			labelShoeTypes[i] = createLabel(mFont, 0.7, 0.115 + (float)(i) * 0.15f, "Standard:No Bonus");
		if (i == 1)
			labelShoeTypes[i] = createLabel(mFont, 0.7, 0.115 + (float)(i) * 0.15f, "Blue:+1 Power");
		if (i == 2)
			labelShoeTypes[i] = createLabel(mFont, 0.7, 0.115 + (float)(i) * 0.15f, "Red:+1 Swerve");
		if (i == 3)
			labelShoeTypes[i] = createLabel(mFont, 0.7, 0.115 + (float)(i) * 0.15f, "Silver:+1 Power,+1 Swerve");
		if (i == 4)
			labelShoeTypes[i] = createLabel(mFont, 0.7, 0.115 + (float)(i) * 0.15f, "Gold:+2 Power,+2 Swerve");
		labelShoeTypes[i]->mLeft = 0.62f + tabButtonShoeTypes[i]->mWidth * 0.15f;

		buttonUnlockShoeTypes[i] = createButton(0.09, 1.0, 0.95, 0.19 + (float)(i) * 0.15f, 0.08f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
		buttonUnlockShoeTypes[i]->setIconTextureName("assets/gui/images/unlock.png", 0.6, 0.0);


		if (i == 1)
			buttonUnlockShoeTypes[i]->mClick = unlockshoe1_click;
		if (i == 2)
			buttonUnlockShoeTypes[i]->mClick = unlockshoe2_click;
		if (i == 3)
			buttonUnlockShoeTypes[i]->mClick = unlockshoe3_click;
		if (i == 4)
			buttonUnlockShoeTypes[i]->mClick = unlockshoe4_click;

		imageGoldShoeTypes[i] = createImage(0.05, 1.0, buttonUnlockShoeTypes[i]->mLeft - buttonUnlockShoeTypes[i]->mWidth * 0.5f, 0.19 + (float)(i) * 0.15f, 0.08, "assets/gui/images/gold.png");
	
		float wt, ht;
		std::stringstream goldtext;
		if (i <= 2)
			goldtext << 125000;
		if (i == 3)
			goldtext << 375000;
		if (i == 4)
			goldtext << 1250000;
		mFont->getTextSize(goldtext.str(), &wt, &ht);

		labelGoldShoeTypes[i] = createLabel(mFont, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 2.0, 0.19 + (float)(i) * 0.15f, goldtext.str().c_str());
		labelGoldShoeTypes[i]->setTextColor(1.0, 0.86, 0.54, 1.0);
		labelGoldShoeTypes[i]->mLeft = imageGoldShoeTypes[i]->mLeft - imageGoldShoeTypes[i]->mWidth * 0.25 - (wt / mWidth);


		if (i == 0)
			tabButtonShoeTypes[i]->mTouchDown = shoetype1_tapped;
		else if (i == 1)
			tabButtonShoeTypes[i]->mTouchDown = shoetype2_tapped;
		else if (i == 2)
			tabButtonShoeTypes[i]->mTouchDown = shoetype3_tapped;
		else if (i == 3)
			tabButtonShoeTypes[i]->mTouchDown = shoetype4_tapped;
		else if (i == 4)
			tabButtonShoeTypes[i]->mTouchDown = shoetype5_tapped;
	}

	for (int i = 0; i < BALL_TYPE_COUNT; i++)
	{
		float bcoffset = 0.11f;
		std::stringstream spath;
		spath << "assets/gui/images/ball";
		spath << (i + 1);
		spath << ".png";

		std::stringstream spathdown;
		spathdown << "assets/gui/images/ball";
		spathdown << (i + 1);
		spathdown << "down.png";


		
		tabButtonBallTypes[i] = createTapButton(0.1, 1.0, 0.67 ,  bcoffset + 0.19 + (float)(i) * 0.19f, 0.08f,  spath.str(), spathdown.str());

		if (app->mProfile->mUnlockedBalls[i] == 0)
			tabButtonBallTypes[i]->mEnabled = false;

		if (i == 0)
			labelBallTypes[i] = createLabel(mFont, 0.7, bcoffset + 0.115 + (float)(i) * 0.19f, "Europass:No Bonus");
		if (i == 1)
			labelBallTypes[i] = createLabel(mFont, 0.7, bcoffset + 0.115 + (float)(i) * 0.19f, "Teamgeist:+1 Poker Face");
		if (i == 2)
			labelBallTypes[i] = createLabel(mFont, 0.7, bcoffset + 0.115 + (float)(i) * 0.19f, "Jabulani:+2 Poker Face");
		
		labelBallTypes[i]->mLeft = 0.62f + tabButtonBallTypes[i]->mWidth * 0.15f;

		buttonUnlockBallTypes[i] = createButton(0.09, 1.0, 0.95, bcoffset + 0.19 + (float)(i) * 0.19f, 0.08f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
		buttonUnlockBallTypes[i]->setIconTextureName("assets/gui/images/unlock.png", 0.6, 0.0);


		if (i == 1)
			buttonUnlockBallTypes[i]->mClick = unlockball1_click;
		if (i == 2)
			buttonUnlockBallTypes[i]->mClick = unlockball2_click;
		

		imageGoldBallTypes[i] = createImage(0.05, 1.0, buttonUnlockBallTypes[i]->mLeft - buttonUnlockBallTypes[i]->mWidth * 0.5f, bcoffset + 0.19 + (float)(i) * 0.19f, 0.08, "assets/gui/images/gold.png");
	
		float wt, ht;
		std::stringstream goldtext;
		if (i <= 1)
			goldtext << 125000;
		if (i == 2)
			goldtext << 375000;
	
		mFont->getTextSize(goldtext.str(), &wt, &ht);

		labelGoldBallTypes[i] = createLabel(mFont, buttonShootPowerUp->mLeft + buttonShootPowerUp->mWidth * 2.0,bcoffset +  0.19 + (float)(i) * 0.19f, goldtext.str().c_str());
		labelGoldBallTypes[i]->setTextColor(1.0, 0.86, 0.54, 1.0);
		labelGoldBallTypes[i]->mLeft = imageGoldBallTypes[i]->mLeft - imageGoldBallTypes[i]->mWidth * 0.25 - (wt / mWidth);


		if (i == 0)
			tabButtonBallTypes[i]->mTouchDown = balltype1_tapped;
		else if (i == 1)
			tabButtonBallTypes[i]->mTouchDown = balltype2_tapped;
		else if (i == 2)
			tabButtonBallTypes[i]->mTouchDown = balltype3_tapped;

	}
	
	disable();
}

void profileMenu::onLanguageChanged()
{	


}


void profileMenu::enable()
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
		buttonShirt->mVisible = true;
		buttonHead->mVisible = true;
		buttonShort->mVisible = true;
		buttonSock->mVisible = true;
		buttonSkills->mVisible = true;


		skills_tapped(0, 0, 0, 0, false);


		if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu)) != NULL)
		{
			if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->mOnlineInvites > 0)
				if (dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites != NULL)
				dynamic_cast<playMenu*>(app->mGui->getMenu(gui::PlayMenu))->imageInvites->mVisible = true;
		}

	}
}

void profileMenu::disable()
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
		buttonShirt->mVisible = false;	
		buttonHead->mVisible = false;	
		buttonShort->mVisible = false;
		buttonSock->mVisible = false;
		buttonSkills->mVisible = false;


		untabsubcomponents();
		untabdowncomponents();



	}
}

void profileMenu::back()
{
	profilemenuback_click(0, 0, 0, 0);
}



