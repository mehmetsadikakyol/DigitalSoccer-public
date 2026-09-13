
#include "matchScreen.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Util/stringUtil.h"
#include "footballCraftApp.h"
#include "localization.h"
#include <sstream>




matchScreen::matchScreen()
{

}

void matchScreen::updatePostGame()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	std::stringstream sscore;
	sscore << app->mGameModeManager->mGoalCount;
	sscore << " - ";
	sscore << app->mGameModeManager->mRivalGoalCount;

	labelResultScore->mText = sscore.str();

	buttonContinue->mVisible = true;

	std::stringstream sflagpath;
	sflagpath << "assets/flagtextures/";
	sflagpath << app->mCountry;
	sflagpath << ".bmp";

	texture* text = fileManager::loadTexture(sflagpath.str().c_str(), false);
	imageCountry->setTexture(0, text);

	std::stringstream sflagpathRiv;
	sflagpathRiv << "assets/flagtextures/";
	sflagpathRiv << app->mRivalCountry;
	sflagpathRiv << ".bmp";

	text = fileManager::loadTexture(sflagpathRiv.str().c_str(), false);
	imageRivalCountry->setTexture(0, text);
}

void matchScreen::updateOnlinePostGame()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));


	buttonContinue->mVisible = true;

	initNetworkInfo serverInitInfo = app->mUserInitNetworkInfo;
	initNetworkInfo clientInitInfo = app->mRivalInitNetworkInfo;
	if (!app->mUserIsServer)
	{
		serverInitInfo = app->mRivalInitNetworkInfo;
		clientInitInfo = app->mUserInitNetworkInfo;
	}



	std::stringstream sflagpath;
	sflagpath << "assets/flagtextures/";
	sflagpath << serverInitInfo.mUserPlayerData.mCountry;
	sflagpath << ".bmp";

	texture* text = fileManager::loadTexture(sflagpath.str().c_str(), false);		
	imageCountry->setTexture(0, text);

	std::stringstream sflagpathRiv;
	sflagpathRiv << "assets/flagtextures/";
	sflagpathRiv << clientInitInfo.mUserPlayerData.mCountry;
	sflagpathRiv << ".bmp";

	text = fileManager::loadTexture(sflagpathRiv.str().c_str(), false);		
	imageRivalCountry->setTexture(0, text);

	std::stringstream sscore;
	if (app->mUserIsServer)
	{
		sscore << app->mGameModeManager->mGoalCount;
		sscore << " - ";
		sscore << app->mGameModeManager->mRivalGoalCount;
	}
	else
	{		
		sscore << app->mGameModeManager->mRivalGoalCount;
		sscore << " - ";
		sscore << app->mGameModeManager->mGoalCount;		
	}

	labelResultScore->mText = sscore.str();

	std::stringstream sr;
	if (app->mGameModeManager->mGoalCount > app->mGameModeManager->mRivalGoalCount)
		sr << "+3";
	else if (app->mGameModeManager->mGoalCount == app->mGameModeManager->mRivalGoalCount)
		sr << "+1";
	else
		sr << "+0";
		
	labelPlusPoints->mText = sr.str();

	float rw,rh;


    bool servertaken = false;
    bool clienttaken = false;
    bool servernametaken = false;
    bool clientnametaken = false;
    
    
    for (int i = 0; i < app->mProfilePictures.size(); i++)
    {
        if (serverInitInfo.mPlayerNetworkId.compare(app->mProfilePictures[i].mOwnerid) == 0)
        {
            servernametaken = true;
            labelGameNick->mText = app->mProfilePictures[i].mNickName;
            if (app->mProfilePictures[i].mAvatarTexture != NULL)
            {
                servertaken = true;
                imageAvatar->setTexture(0 , app->mProfilePictures[i].mAvatarTexture);
            }
        }
        else if (clientInitInfo.mPlayerNetworkId.compare(app->mProfilePictures[i].mOwnerid) == 0)
        {
            clientnametaken = true;
            labelGameRivalNick->mText = app->mProfilePictures[i].mNickName;
            if (app->mProfilePictures[i].mAvatarTexture != NULL)
            {
                clienttaken = true;
                imageRivalAvatar->setTexture(0 , app->mProfilePictures[i].mAvatarTexture);
            }
        }
    }
    
    if (!clienttaken || !servertaken)
    {
        text = fileManager::loadTexture("assets/gui/images/avatar.png", false);
    }
    if (!servertaken)
    {
        imageAvatar->setTexture(0, text);
    }
    if (!servernametaken)
    {
        labelGameNick->mText = ToStdString(serverInitInfo.mUserPlayerData.mPlayerNickName);
    }
    
    if (!clienttaken)
    {
        imageRivalAvatar->setTexture(0, text);
    }
    if (!clientnametaken)
    {
        labelGameRivalNick->mText = ToStdString(clientInitInfo.mUserPlayerData.mPlayerNickName);
    }


	men->mFont->getTextSize(labelGameRivalNick->mText,&rw,&rh);
	labelGameRivalNick->mLeft = imageRivalAvatar->mLeft - 0.01 - rw / men->mWidth;
}

void matchScreen::updateOnline()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	initNetworkInfo serverInitInfo = app->mUserInitNetworkInfo;
	initNetworkInfo clientInitInfo = app->mRivalInitNetworkInfo;
	if (!app->mUserIsServer)
	{
		serverInitInfo = app->mRivalInitNetworkInfo;
		clientInitInfo = app->mUserInitNetworkInfo;
	}



	std::stringstream sflagpath;
	sflagpath << "assets/flagtextures/";
	sflagpath << serverInitInfo.mUserPlayerData.mCountry;
	sflagpath << ".bmp";

	texture* text = fileManager::loadTexture(sflagpath.str().c_str(), false);		
	imageCountry->setTexture(0, text);

	std::stringstream sflagpathRiv;
	sflagpathRiv << "assets/flagtextures/";
	sflagpathRiv << clientInitInfo.mUserPlayerData.mCountry;
	sflagpathRiv << ".bmp";

	text = fileManager::loadTexture(sflagpathRiv.str().c_str(), false);		
	imageRivalCountry->setTexture(0, text);


	labelTeam->mText = ToStdString(serverInitInfo.mTeamName);


	labelRivalTeam->mText = ToStdString(clientInitInfo.mTeamName);
	float rw,rh;
	men->mSmallFont->getTextSize(labelRivalTeam->mText,&rw,&rh);
	labelRivalTeam->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth - 0.005;

	////////////////////////////////////////////////////////////////////



	std::stringstream sp;
	sp << serverInitInfo.mOnlineMedals;
	labelOnlinePoints->mText = sp.str();

	men->mFont->getTextSize(labelOnlinePoints->mText,&rw,&rh);
	labelOnlinePoints->mLeft = (2 * imageOnlinePoints->mLeft + imageOnlinePoints->mWidth) * 0.5 - (rw * 0.5f) / men->mWidth;

	std::stringstream sp2;
	sp2 << clientInitInfo.mOnlineMedals;
	labelRivalOnlinePoints->mText = sp2.str();

	men->mFont->getTextSize(labelRivalOnlinePoints->mText,&rw,&rh);
	labelRivalOnlinePoints->mLeft = (2 * imageRivalOnlinePoints->mLeft + imageRivalOnlinePoints->mWidth) * 0.5 - (rw * 0.5f) / men->mWidth;


	bool servertaken = false;
	bool clienttaken = false;
    bool servernametaken = false;
    bool clientnametaken = false;


	for (int i = 0; i < app->mProfilePictures.size(); i++)
	{
		if (serverInitInfo.mPlayerNetworkId.compare(app->mProfilePictures[i].mOwnerid) == 0)
		{
            servernametaken = true;
            labelGameNick->mText = app->mProfilePictures[i].mNickName;
            if (app->mProfilePictures[i].mAvatarTexture != NULL)
            {
                servertaken = true;
                imageAvatar->setTexture(0 , app->mProfilePictures[i].mAvatarTexture);
            }
		}
		else if (clientInitInfo.mPlayerNetworkId.compare(app->mProfilePictures[i].mOwnerid) == 0)
		{
            clientnametaken = true;
            labelGameRivalNick->mText = app->mProfilePictures[i].mNickName;
            if (app->mProfilePictures[i].mAvatarTexture != NULL)
            {
                clienttaken = true;
                imageRivalAvatar->setTexture(0 , app->mProfilePictures[i].mAvatarTexture);
            }
		}
	}

	if (!clienttaken || !servertaken)
	{
		text = fileManager::loadTexture("assets/gui/images/avatar.png", false);		
	}
	if (!servertaken)
	{
		imageAvatar->setTexture(0, text);
	}
    if (!servernametaken)
    {
        labelGameNick->mText = ToStdString(serverInitInfo.mUserPlayerData.mPlayerNickName);
    }
    
	if (!clienttaken)
	{
		imageRivalAvatar->setTexture(0, text);
	}
    if (!clientnametaken)
    {
        labelGameRivalNick->mText = ToStdString(clientInitInfo.mUserPlayerData.mPlayerNickName);
    }


	men->mFont->getTextSize(labelGameRivalNick->mText,&rw,&rh);
	labelGameRivalNick->mLeft = imageRivalAvatar->mLeft - 0.01 - rw / men->mWidth;

	/////////////////////////////////////////////////////////////////

	std::stringstream ss1;
	ss1 << serverInitInfo.mShotPowerStars;
	std::stringstream ss2;
	ss2 << serverInitInfo.mSwerveStars;
	std::stringstream ss3;
	ss3 << serverInitInfo.mPokerFaceStars;
	std::stringstream ss4;
	ss4 << serverInitInfo.mKeeperSizeStars;
	std::stringstream ss5;
	ss5 << serverInitInfo.mKeeperSpeedStars;
	std::stringstream ss6;
	ss6 << serverInitInfo.mKeeperAnticipitationStars;

	labelShootPowerVal->mText = ss1.str();
	labelSwerveVal->mText = ss2.str();
	labelPokerFaceVal->mText = ss3.str();
	labelSizeVal->mText = ss4.str();
	labelSpeedVal->mText = ss5.str();
	labelAnticipationVal->mText = ss6.str();




	std::stringstream ssr1;
	ssr1 << clientInitInfo.mShotPowerStars;
	std::stringstream ssr2;
	ssr2 << clientInitInfo.mSwerveStars;
	std::stringstream ssr3;
	ssr3 << clientInitInfo.mPokerFaceStars;
	std::stringstream ssr4;
	ssr4 << clientInitInfo.mKeeperSizeStars;
	std::stringstream ssr5;
	ssr5 << clientInitInfo.mKeeperSpeedStars;
	std::stringstream ssr6;
	ssr6 << clientInitInfo.mKeeperAnticipitationStars;

	labelShootPowerValRival->mText = ssr1.str();
	labelSwerveValRival->mText = ssr2.str();
	labelPokerFaceValRival->mText = ssr3.str();
	labelSizeValRival->mText = ssr4.str();
	labelSpeedValRival->mText = ssr5.str();
	labelAnticipationValRival->mText = ssr6.str();

	men->mSmallFont->getTextSize(labelShootPowerValRival->mText,&rw,&rh);
	labelShootPowerValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelSwerveValRival->mText,&rw,&rh);
	labelSwerveValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelPokerFaceValRival->mText,&rw,&rh);
	labelPokerFaceValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelSizeValRival->mText,&rw,&rh);
	labelSizeValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelSpeedValRival->mText,&rw,&rh);
	labelSpeedValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelAnticipationValRival->mText,&rw,&rh);
	labelAnticipationValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

}

void matchScreen::update()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));


	std::stringstream sflagpath;
	sflagpath << "assets/flagtextures/";
	sflagpath << app->mCountry;
	sflagpath << ".bmp";

	texture* text = fileManager::loadTexture(sflagpath.str().c_str(), false);		
	imageCountry->setTexture(0, text);

	std::stringstream sflagpathRiv;
	sflagpathRiv << "assets/flagtextures/";
	sflagpathRiv << app->mRivalCountry;
	sflagpathRiv << ".bmp";

	text = fileManager::loadTexture(sflagpathRiv.str().c_str(), false);		
	imageRivalCountry->setTexture(0, text);


	labelTeam->mText = ToStdString(app->mTeamName);


	labelRivalTeam->mText = ToStdString(app->mRivalTeamName);
	float rw,rh;
	men->mSmallFont->getTextSize(labelRivalTeam->mText,&rw,&rh);
	labelRivalTeam->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth - 0.005;

	int powerbonus = 0;
	int swervebonus = 0;
	int pokerfacebonus = 0;

	if (app->mPlayer->mShoeType == 1 || app->mPlayer->mShoeType == 3)
		powerbonus = 1;
	if (app->mPlayer->mShoeType == 4)
		powerbonus = 2;

	if (app->mPlayer->mShoeType == 2 ||app-> mPlayer->mShoeType == 3)
		swervebonus = 1;
	if (app->mPlayer->mShoeType == 4)
		swervebonus = 2;

	if (app->mPlayer->mBallType == 1)
		pokerfacebonus = 1;
	if (app->mPlayer->mBallType == 2)
		pokerfacebonus = 2;

	std::stringstream ss1;
	ss1 << app->mProfile->mShotPowerStars + powerbonus;
	std::stringstream ss2;
	ss2 << app->mProfile->mSwerveStars + swervebonus;
	std::stringstream ss3;
	ss3 << app->mProfile->mPokerFaceStars + pokerfacebonus;
	std::stringstream ss4;
	ss4 << app->mProfile->mKeeperSizeStars;
	std::stringstream ss5;
	ss5 << app->mProfile->mKeeperSpeedStars;
	std::stringstream ss6;
	ss6 << app->mProfile->mKeeperAnticipitationStars;

	labelShootPowerVal->mText = ss1.str();
	labelSwerveVal->mText = ss2.str();
	labelPokerFaceVal->mText = ss3.str();
	labelSizeVal->mText = ss4.str();
	labelSpeedVal->mText = ss5.str();
	labelAnticipationVal->mText = ss6.str();




	std::stringstream ssr1;
	ssr1 << app->mCurrentStage.mShotPowerStars + app->mCurrentStage.mDifficulty * 3;
	std::stringstream ssr2;
	ssr2 << app->mCurrentStage.mSwerveStars + app->mCurrentStage.mDifficulty * 3;
	std::stringstream ssr3;
	ssr3 << app->mCurrentStage.mPokerFaceStars + app->mCurrentStage.mDifficulty * 3;
	std::stringstream ssr4;
	ssr4 << app->mCurrentStage.mKeeperSizeStars + app->mCurrentStage.mDifficulty * 2;
	std::stringstream ssr5;
	ssr5 << app->mCurrentStage.mKeeperSpeedStars + app->mCurrentStage.mDifficulty * 3;
	std::stringstream ssr6;
	ssr6 << app->mCurrentStage.mKeeperAnticipitationStars + app->mCurrentStage.mDifficulty * 3;

	labelShootPowerValRival->mText = ssr1.str();
	labelSwerveValRival->mText = ssr2.str();
	labelPokerFaceValRival->mText = ssr3.str();
	labelSizeValRival->mText = ssr4.str();
	labelSpeedValRival->mText = ssr5.str();
	labelAnticipationValRival->mText = ssr6.str();

	men->mSmallFont->getTextSize(labelShootPowerValRival->mText,&rw,&rh);
	labelShootPowerValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelSwerveValRival->mText,&rw,&rh);
	labelSwerveValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelPokerFaceValRival->mText,&rw,&rh);
	labelPokerFaceValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelSizeValRival->mText,&rw,&rh);
	labelSizeValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelSpeedValRival->mText,&rw,&rh);
	labelSpeedValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

	men->mSmallFont->getTextSize(labelAnticipationValRival->mText,&rw,&rh);
	labelAnticipationValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;

}


void matchScreen::render()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	imageBack->render(NULL);


	////////////////////////////////////////////////

	if (app->mGameMode == footballCraftApp::OnlineMode)
	{
		imageAvatar->render(NULL);
		imageRivalAvatar->render(NULL);

		imageOnlinePoints->render(NULL);
		imageRivalOnlinePoints->render(NULL);

		men->mFont->render(labelGameNick->mText, labelGameNick->mLeft * men->mWidth, labelGameNick->mTop * men->mHeight,1,1,1, 1.0f);

		men->mFont->render(labelGameRivalNick->mText, labelGameRivalNick->mLeft * men->mWidth, labelGameRivalNick->mTop * men->mHeight, 1, 1, 1, 1.0f);

		men->mFont->render(labelOnlinePoints->mText, labelOnlinePoints->mLeft * men->mWidth, labelOnlinePoints->mTop * men->mHeight,1,1,1, 1.0f);

		men->mFont->render(labelRivalOnlinePoints->mText, labelRivalOnlinePoints->mLeft * men->mWidth, labelRivalOnlinePoints->mTop * men->mHeight, 1, 1, 1, 1.0f);
	}

	///////////////////////////////////////

	men->mFont->render(labelVs->mText, labelVs->mLeft * men->mWidth, labelVs->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);

	men->mBiggerFont->render(labelLoading->mText, labelLoading->mLeft * men->mWidth, labelLoading->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);



	men->mSmallFont->render(labelTeam->mText, labelTeam->mLeft * men->mWidth, labelTeam->mTop * men->mHeight, 0.1f, 0.1f, 0.1f, 1.0f);

	men->mSmallFont->render(labelRivalTeam->mText, labelRivalTeam->mLeft * men->mWidth, labelRivalTeam->mTop * men->mHeight, 0.1f, 0.1f, 0.1f, 1.0f);

	men->mSmallFont->render(labelShootPower->mText, labelShootPower->mLeft * men->mWidth, labelShootPower->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSwerve->mText, labelSwerve->mLeft * men->mWidth, labelSwerve->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelPokerFace->mText, labelPokerFace->mLeft * men->mWidth, labelPokerFace->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSize->mText, labelSize->mLeft * men->mWidth, labelSize->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSpeed->mText, labelSpeed->mLeft * men->mWidth, labelSpeed->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelAnticipation->mText, labelAnticipation->mLeft * men->mWidth, labelAnticipation->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);

	men->mSmallFont->render(labelShootPowerVal->mText, labelShootPowerVal->mLeft * men->mWidth, labelShootPowerVal->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSwerveVal->mText, labelSwerveVal->mLeft * men->mWidth, labelSwerveVal->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelPokerFaceVal->mText, labelPokerFaceVal->mLeft * men->mWidth, labelPokerFaceVal->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSizeVal->mText, labelSizeVal->mLeft * men->mWidth, labelSizeVal->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSpeedVal->mText, labelSpeedVal->mLeft * men->mWidth, labelSpeedVal->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelAnticipationVal->mText, labelAnticipationVal->mLeft * men->mWidth, labelAnticipationVal->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);

	men->mSmallFont->render(labelShootPowerValRival->mText, labelShootPowerValRival->mLeft * men->mWidth, labelShootPowerValRival->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSwerveValRival->mText, labelSwerveValRival->mLeft * men->mWidth, labelSwerveValRival->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelPokerFaceValRival->mText, labelPokerFaceValRival->mLeft * men->mWidth, labelPokerFaceValRival->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSizeValRival->mText, labelSizeValRival->mLeft * men->mWidth, labelSizeValRival->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelSpeedValRival->mText, labelSpeedValRival->mLeft * men->mWidth, labelSpeedValRival->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
	men->mSmallFont->render(labelAnticipationValRival->mText, labelAnticipationValRival->mLeft * men->mWidth, labelAnticipationValRival->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);



	imageCountry->render(NULL);

	imageRivalCountry->render(NULL);

}

void matchScreen::renderPostGame()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	imageBack->render(NULL);

	men->mFont->render(labelResultScore->mText, labelResultScore->mLeft * men->mWidth, labelResultScore->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);

	if (app->mGameMode == footballCraftApp::OnlineMode)
	{
		imageAvatar->render(NULL);
		imageRivalAvatar->render(NULL);

		
		men->mFont->render(labelGameNick->mText, labelGameNick->mLeft * men->mWidth, labelGameNick->mTop * men->mHeight,1,1,1, 1.0f);

		men->mFont->render(labelGameRivalNick->mText, labelGameRivalNick->mLeft * men->mWidth, labelGameRivalNick->mTop * men->mHeight, 1, 1, 1, 1.0f);
	}


	men->mSmallFont->render(labelTeam->mText, labelTeam->mLeft * men->mWidth, labelTeam->mTop * men->mHeight, 0.1f, 0.1f, 0.1f, 1.0f);

	men->mSmallFont->render(labelRivalTeam->mText, labelRivalTeam->mLeft * men->mWidth, labelRivalTeam->mTop * men->mHeight, 0.1f, 0.1f, 0.1f, 1.0f);


	glUniform1f(imageCountry->mProgramObject->mScreenFactorUniform, 1.0f);

	imageCountry->render(NULL);

	glUniform1f(imageRivalCountry->mProgramObject->mScreenFactorUniform, 1.0f);

	imageRivalCountry->render(NULL);

	


	if (app->mGameMode == footballCraftApp::OnlineMode)
	{
		men->mFont->render(labelPlusPoints->mText, labelPlusPoints->mLeft * men->mWidth, labelPlusPoints->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
		imagePlusPoints->render(NULL);

		if (app->mGameModeManager->mGoalCount > app->mGameModeManager->mRivalGoalCount)
		{
			men->mBiggerFont->render(labelWin->mText, labelWin->mLeft * men->mWidth, labelWin->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
		}
		else if (app->mGameModeManager->mGoalCount == app->mGameModeManager->mRivalGoalCount)
		{
			men->mBiggerFont->render(labelDraw->mText, labelDraw->mLeft * men->mWidth, labelDraw->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
		}
		else
		{
			men->mBiggerFont->render(labelLose->mText, labelLose->mLeft * men->mWidth, labelLose->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
		}
	}
	else
	{
		if (app->mGameModeManager->mGoalCount > app->mGameModeManager->mRivalGoalCount)
		{
			men->mBiggerFont->render(labelSuccessVal->mText, labelSuccessVal->mLeft * men->mWidth, labelSuccessVal->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
		}
		else
		{
			men->mBiggerFont->render(labelFailVal->mText, labelFailVal->mLeft * men->mWidth, labelFailVal->mTop * men->mHeight, 1.0f, 1.0f, 1.0f, 1.0f);
		}
	}
}

void continue_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	app->mMatchScreen->buttonContinue->mVisible = false;
	app->mShowMatchResult = false;

	app->mGui->setMenu(gui::PlayMenu);


	//engine::getInstance()->mSoundManager->stopSound(14);

	if (!engine::getInstance()->mSoundManager->isSoundPlaying(13))
		engine::getInstance()->mSoundManager->playSound(13);

	app->showInterstitialAds();
}

void matchScreen::load()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	float w = engine::getInstance()->mRenderer->mWidth;
	float h = engine::getInstance()->mRenderer->mHeight;

	float rw,rh;

    float maxAspect = w / h;
    if (maxAspect < 2.0f)
        maxAspect = 2.0f;
    
	imageBack = men->createImage(1.0f, maxAspect, 0.5f, 0.5f, 0.1f, "assets/gui/images/matchscreen.png");
	imageBack->mVisible = false;




	labelVs = men->createLabel(men->mFont, 0.5f, 0.1660f, L(STR_VS));
	labelVs->mVisible = false;

	labelResultScore = men->createLabel(men->mFont, 0.5f, 0.162f, "0 - 0");
	labelResultScore->mVisible = false;

	labelSuccessVal= men->createLabel(men->mBiggerFont, 0.5f, 0.33f, L(STR_SUCCEED));
	labelSuccessVal->mVisible = false;

	labelFailVal= men->createLabel(men->mBiggerFont, 0.5f, 0.33f, L(STR_FAILED));
	labelFailVal->mVisible = false;

	labelWin= men->createLabel(men->mBiggerFont, 0.5f, 0.28f, L(STR_YOU_WIN));
	labelWin->mVisible = false;

	labelDraw= men->createLabel(men->mBiggerFont, 0.5f, 0.28f, L(STR_DRAW));
	labelDraw->mVisible = false;

	labelLose= men->createLabel(men->mBiggerFont, 0.5f, 0.28f, L(STR_YOU_LOSE));
	labelLose->mVisible = false;

	labelPlusPoints= men->createLabel(men->mFont, 0.5f, 0.37f, "+0");
	labelPlusPoints->mVisible = false;
	
	imagePlusPoints = men->createImage(0.06, 1.0, 0.5, 0.37, 0.07f, "assets/gui/images/points.png");
	labelPlusPoints->mLeft -= imagePlusPoints->mWidth * 0.5f + 0.0025;
	men->mFont->getTextSize(labelPlusPoints->mText,&rw,&rh);
	
	imagePlusPoints->mLeft =  labelPlusPoints->mLeft + rw / men->mWidth + 0.005;
	imagePlusPoints->resize(imagePlusPoints->mLeft,imagePlusPoints->mTop,imagePlusPoints->mWidth,imagePlusPoints->mHeight);
	imagePlusPoints->mVisible = false;


	buttonContinue = men->createButton(0.1f, 2.1f, 0.5f, 0.5f, 0.05f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonContinue->mText = L(STR_CONTINUE);
	buttonContinue->mVerticalTextOffset = -0.0025f;
	buttonContinue->mClick = continue_click;
	buttonContinue->mVisible = false;

	labelLoading = men->createLabel(men->mBiggerFont, 0.5f, 0.65f, L(STR_LOADING));
	labelLoading->mVisible = false;

	imageCountry = men->createImage(0.04, 1.5f, imageBack->mLeft + 0.35f * imageBack->mWidth, 0.1660f, 0.08, "assets/flagtextures/US.bmp");
	imageCountry->mVisible = false;

	imageRivalCountry = men->createImage(0.04, 1.5f, imageBack->mLeft + 0.65f * imageBack->mWidth, 0.1660f, 0.08, "assets/flagtextures/UK.bmp");
	imageRivalCountry->mVisible = false;

	labelTeam = men->createLabel(men->mSmallFont, 0.5f, 0.1660f, "Team 1");
	labelTeam->mLeft = imageCountry->mLeft + imageCountry->mWidth + 0.005;
	labelTeam->mVisible = false;

	labelRivalTeam = men->createLabel(men->mSmallFont, 0.5f, 0.1660f, "Team 2");	
	men->mSmallFont->getTextSize(labelRivalTeam->mText,&rw,&rh);
	labelRivalTeam->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth - 0.005;
	labelRivalTeam->mVisible = false;

	imageAvatar = men->createImage(0.1, 1.0, 0.25, 0.07, 0.08f, "assets/gui/images/avatar.png");
	imageAvatar->mLeft = imageCountry->mLeft - imageAvatar->mWidth * 1.75;
	imageAvatar->resize(imageAvatar->mLeft,imageAvatar->mTop,imageAvatar->mWidth,imageAvatar->mHeight);
	imageAvatar->mVisible = false;
	imageRivalAvatar = men->createImage(0.1, 1.0, 0.75, 0.07,0.08f, "assets/gui/images/avatar.png");
	imageRivalAvatar->mLeft = imageRivalCountry->mLeft + imageRivalCountry->mWidth + 0.75 * imageAvatar->mWidth;
	imageRivalAvatar->resize(imageRivalAvatar->mLeft,imageRivalAvatar->mTop,imageRivalAvatar->mWidth,imageRivalAvatar->mHeight);
	imageRivalAvatar->mVisible = false;

	labelGameNick = men->createLabel(men->mFont, 0.5f, 0.07f, "Player 1");
	labelGameNick->mLeft = imageAvatar->mLeft + imageAvatar->mWidth + 0.01;
	labelGameNick->mVisible = false;

	labelGameRivalNick = men->createLabel(men->mFont, 0.5f, 0.07f, "Player 2");
	men->mFont->getTextSize(labelGameRivalNick->mText,&rw,&rh);
	labelGameRivalNick->mLeft = imageRivalAvatar->mLeft - 0.01 - rw / men->mWidth;
	labelGameRivalNick->mVisible = false;


	imageOnlinePoints = men->createImage(0.05, 1.0, 0.25, 0.095,0.07f, "assets/gui/images/points.png");
	imageOnlinePoints->mLeft =  imageAvatar->mLeft - imageOnlinePoints->mWidth - 0.01;
	imageOnlinePoints->resize(imageOnlinePoints->mLeft,imageOnlinePoints->mTop,imageOnlinePoints->mWidth,imageOnlinePoints->mHeight);
	imageOnlinePoints->mVisible = false;

	imageRivalOnlinePoints = men->createImage(0.05, 1.0, 0.25, 0.095,0.07f, "assets/gui/images/points.png");
	imageRivalOnlinePoints->mLeft =  imageRivalAvatar->mLeft + imageRivalAvatar->mWidth + 0.01;
	imageRivalOnlinePoints->resize(imageRivalOnlinePoints->mLeft,imageRivalOnlinePoints->mTop,imageRivalOnlinePoints->mWidth,imageRivalOnlinePoints->mHeight);
	imageRivalOnlinePoints->mVisible = false;

	labelOnlinePoints = men->createLabel(men->mFont, 0.5f, 0.04f, "22");
	labelOnlinePoints->mVisible = false;	

	labelRivalOnlinePoints = men->createLabel(men->mFont, 0.5f, 0.04f, "22");
	labelRivalOnlinePoints->mVisible = false;	



	float lineoff = 0.06;

	labelShootPower = men->createLabel(men->mSmallFont, 0.5, 0.25f + 0.0 * lineoff, L(STR_SHOOT_POWER));
	labelShootPower->mVisible = false;

	labelSwerve = men->createLabel(men->mSmallFont, 0.5, 0.25f + 1.0 * lineoff, L(STR_SWERVE));
	labelSwerve->mVisible = false;

	labelPokerFace = men->createLabel(men->mSmallFont, 0.5, 0.25f + 2.0 * lineoff, L(STR_POKER_FACE));
	labelPokerFace->mVisible = false;

	labelSize = men->createLabel(men->mSmallFont, 0.5f, 0.25 + 3.0 * lineoff, L(STR_SIZE));
	labelSize->mVisible = false;

	labelSpeed = men->createLabel(men->mSmallFont, 0.5f, 0.25 + 4.0 * lineoff, L(STR_SPEED));
	labelSpeed->mVisible = false;

	labelAnticipation = men->createLabel(men->mSmallFont, 0.5, 0.25f + 5.0 * lineoff, L(STR_ANTICIPATION));
	labelAnticipation->mVisible = false;



	labelShootPowerVal = men->createLabel(men->mSmallFont, imageCountry->mLeft + imageCountry->mWidth, 0.25f + 0.0 * lineoff, "0");
	labelShootPowerVal->mLeft = imageCountry->mLeft + imageCountry->mWidth;
	labelShootPowerVal->mVisible = false;

	labelSwerveVal = men->createLabel(men->mSmallFont, imageCountry->mLeft + imageCountry->mWidth, 0.25f + 1.0 * lineoff, "0");
	labelSwerveVal->mLeft = imageCountry->mLeft + imageCountry->mWidth;
	labelSwerveVal->mVisible = false;

	labelPokerFaceVal = men->createLabel(men->mSmallFont,imageCountry->mLeft + imageCountry->mWidth, 0.25f + 2.0 * lineoff, "0");
	labelPokerFaceVal->mLeft = imageCountry->mLeft + imageCountry->mWidth;
	labelPokerFaceVal->mVisible = false;

	labelSizeVal = men->createLabel(men->mSmallFont, imageCountry->mLeft + imageCountry->mWidth, 0.25f + 3.0 * lineoff, "0");
	labelSizeVal->mLeft = imageCountry->mLeft + imageCountry->mWidth;
	labelSizeVal->mVisible = false;

	labelSpeedVal = men->createLabel(men->mSmallFont, imageCountry->mLeft + imageCountry->mWidth, 0.25f + 4.0 * lineoff, "0");
	labelSpeedVal->mLeft = imageCountry->mLeft + imageCountry->mWidth;
	labelSpeedVal->mVisible = false;

	labelAnticipationVal = men->createLabel(men->mSmallFont, imageCountry->mLeft + imageCountry->mWidth, 0.25f + 5.0 * lineoff, "0");
	labelAnticipationVal->mLeft = imageCountry->mLeft + imageCountry->mWidth;
	labelAnticipationVal->mVisible = false;


	labelShootPowerValRival = men->createLabel(men->mSmallFont, imageRivalCountry->mLeft, 0.25f + 0.0 * lineoff, "0");
	men->mSmallFont->getTextSize(labelShootPowerValRival->mText,&rw,&rh);
	labelShootPowerValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;
	labelShootPowerValRival->mVisible = false;

	labelSwerveValRival = men->createLabel(men->mSmallFont, imageRivalCountry->mLeft, 0.25f + 1.0 * lineoff, "0");
	men->mSmallFont->getTextSize(labelSwerveValRival->mText,&rw,&rh);
	labelSwerveValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;
	labelSwerveValRival->mVisible = false;

	labelPokerFaceValRival = men->createLabel(men->mSmallFont,imageRivalCountry->mLeft, 0.25f + 2.0 * lineoff, "0");
	men->mSmallFont->getTextSize(labelPokerFaceValRival->mText,&rw,&rh);
	labelPokerFaceValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;
	labelPokerFaceValRival->mVisible = false;

	labelSizeValRival = men->createLabel(men->mSmallFont, imageRivalCountry->mLeft , 0.25f + 3.0 * lineoff, "0");
	men->mSmallFont->getTextSize(labelSizeValRival->mText,&rw,&rh);
	labelSizeValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;
	labelSizeValRival->mVisible = false;

	labelSpeedValRival = men->createLabel(men->mSmallFont, imageRivalCountry->mLeft , 0.25f + 4.0 * lineoff, "0");
	men->mSmallFont->getTextSize(labelSpeedValRival->mText,&rw,&rh);
	labelSpeedValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;
	labelSpeedValRival->mVisible = false;

	labelAnticipationValRival = men->createLabel(men->mSmallFont, imageRivalCountry->mLeft, 0.25f + 5.0 * lineoff, "0");
	men->mSmallFont->getTextSize(labelAnticipationValRival->mText,&rw,&rh);
	labelAnticipationValRival->mLeft = imageRivalCountry->mLeft - rw / (float)men->mWidth;
	labelAnticipationValRival->mVisible = false;





}
