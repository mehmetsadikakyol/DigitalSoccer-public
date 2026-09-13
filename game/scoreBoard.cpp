
#include "scoreBoard.h"
#include "footballCraftApp.h"
#include <sstream>


scoreBoard::scoreBoard()
{

}

void scoreBoard::render()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	if (app->mGameStatus == footballCraftApp::ShotDecideStatus || app->mGameStatus == footballCraftApp::ShotWatchStatus )
	{
		float w = engine::getInstance()->mRenderer->mWidth;
		float h = engine::getInstance()->mRenderer->mHeight;


		float ww = (0.1 * h) / w;

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		for(int i = 0; i < 10; i++)
		{
			numberImages[i]->mColor[0] = 1.0f;
			numberImages[i]->mColor[1] = 1.0f;
			numberImages[i]->mColor[2] = 1.0f;
			numberImages[i]->mColor[3] = 1.0f;
		}
		meterImage->mColor[0] = 1.0f;
		meterImage->mColor[1] = 1.0f;
		meterImage->mColor[2] = 1.0f;
		meterImage->mColor[3] = 1.0f;

		dotImage->mColor[0] = 1.0f;
		dotImage->mColor[1] = 1.0f;
		dotImage->mColor[2] = 1.0f;
		dotImage->mColor[3] = 1.0f;

		float a = app->mSoccerField->mSoccerFieldLenght / 2.0f - app->mBall->mBallPos.z;
		float b = app->mBall->mBallPos.x;
		float len = sqrt(a * a + b * b);

		int ilen = len;
		int num1 = ilen / 10;
		int num2 = ilen % 10;
		int num3 = (float)(len - ilen) * 10.0f;

		if(num1 > 0)
		{
			numberImages[num1]->resize(0.18f + ww * 0.0f, 0.85f, ww, 0.1, 0.18f);
			numberImages[num1]->render(engine::getInstance()->mRenderer->mScene->getCamera());
		}

		numberImages[num2]->resize(0.18f + ww * 0.5f, 0.85f, ww, 0.1, 0.16f);
		numberImages[num2]->render(engine::getInstance()->mRenderer->mScene->getCamera());

		dotImage->resize(0.18f + ww * 0.8f, 0.85f, ww, 0.1, 0.14f);
		dotImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

		numberImages[num3]->resize(0.18f + ww * 1.1f, 0.85f, ww, 0.1, 0.12f);
		numberImages[num3]->render(engine::getInstance()->mRenderer->mScene->getCamera());

		meterImage->resize(0.18f + ww * 1.6f, 0.85f, ww, 0.1, 0.1f);
		meterImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

		glDisable(GL_BLEND);

	}
    
	if (app->mGameStatus == footballCraftApp::ShotConfirmedStatus  && app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1250)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        
        strikeImage->render(engine::getInstance()->mRenderer->mScene->getCamera());
        glDisable(GL_BLEND);
        
    }


	if (app->mGameStatus == footballCraftApp::ShotStartedStatus || ((app->mGameStatus == footballCraftApp::ReplayStatus || app->mGameStatus == footballCraftApp::ReplayStartedStatus)))
	{
		int index = app->mShotLifeTime * 100.0f;
        
        if (app->mGameStatus == footballCraftApp::ShotStartedStatus && index < app->mShotCalculator->mReplayData->mTargetIndex && app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1250)
        {
            glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            
            strikeImage->render(engine::getInstance()->mRenderer->mScene->getCamera());
            glDisable(GL_BLEND);

        }
        
		if (index > app->mShotCalculator->mReplayData->mTargetIndex || ((app->mGameStatus == footballCraftApp::ReplayStatus || app->mGameStatus == footballCraftApp::ReplayStartedStatus) ))
		{


			float w = engine::getInstance()->mRenderer->mWidth;
			float h = engine::getInstance()->mRenderer->mHeight;


			float starH = 0.1334f;
			float ww = (0.2 * h) / w;
			float ww3 = (starH * h) / w;

			float adOffset = 0.0f;

			/*if (app->mProVersion != 1 && app->mGameStatus == footballCraftApp::ShotStartedStatus)
			{
				int adH = (int)(50.01f * engine::getInstance()->mRenderer->mDensity);

				adOffset = (float)(adH) / (float)(engine::getInstance()->mRenderer->mHeight);

			}*/

			glEnable(GL_BLEND);  
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			int num1 = -1;
			int num2 = -1;
			int num3 = -1;
			int num4 = -1;

			if (app->mShotCalculator->mReplayData->mReplayRawData.mScore > 9999)
				app->mShotCalculator->mReplayData->mReplayRawData.mScore = 9999;
			if (app->mShotCalculator->mReplayData->mReplayRawData.mScore < 0)
				app->mShotCalculator->mReplayData->mReplayRawData.mScore = 0;


			if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1000)
			{
				for(int i = 0; i < 10; i++)
				{
					numberImages[i]->mColor[0] = 1.07f;
					numberImages[i]->mColor[1] = 0.87f;
					numberImages[i]->mColor[2] = 0.0f;
					numberImages[i]->mColor[3] = 1.0f;
				}
                
                
				starImage->mColor[0] = 1.07f;
				starImage->mColor[1] = 0.87f;
				starImage->mColor[2] = 0.0f;
				starImage->mColor[3] = 1.0f;
                
                if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1250)
                {
                    for(int i = 0; i < 10; i++)
                    {
                        numberImages[i]->mColor[0] = 1.27f;
                        numberImages[i]->mColor[1] = 0.6f;
                        numberImages[i]->mColor[2] = 0.0f;
                        numberImages[i]->mColor[3] = 1.0f;
                    }
                    
                    starImage->mColor[0] = 1.27f;
                    starImage->mColor[1] = 0.6f;
                    starImage->mColor[2] = 0.0f;
                    starImage->mColor[3] = 1.0f;
                }

			}
			else if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 750)
			{
				for(int i = 0; i < 10; i++)
				{
					numberImages[i]->mColor[0] = 0.0f;
					numberImages[i]->mColor[1] = 0.9f;
					numberImages[i]->mColor[2] = 0.2f;
					numberImages[i]->mColor[3] = 1.0f;
				}

				starImage->mColor[0] = 0.0f;
				starImage->mColor[1] = 0.9f;
				starImage->mColor[2] = 0.2f;
				starImage->mColor[3] = 1.0f;
			}

			else if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 500)
			{
				for(int i = 0; i < 10; i++)
				{
					numberImages[i]->mColor[0] = 0.0f;
					numberImages[i]->mColor[1] = 0.2f;
					numberImages[i]->mColor[2] = 0.9f;
					numberImages[i]->mColor[3] = 1.0f;
				}

				starImage->mColor[0] = 0.0f;
				starImage->mColor[1] = 0.2f;
				starImage->mColor[2] = 0.9f;
				starImage->mColor[3] = 1.0f;
			}
			else
			{
				for(int i = 0; i < 10; i++)
				{
					numberImages[i]->mColor[0] = 1.0f;
					numberImages[i]->mColor[1] = 1.0f;
					numberImages[i]->mColor[2] = 1.0f;
					numberImages[i]->mColor[3] = 1.0f;
				}
				starImage->mColor[0] = 1.0f;
				starImage->mColor[1] = 1.0f;
				starImage->mColor[2] = 1.0f;
				starImage->mColor[3] = 1.0f;
			}

			if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1000 && app->mShotCalculator->mReplayData->mReplayRawData.mScore < 10000)
			{

				num1 = app->mShotCalculator->mReplayData->mReplayRawData.mScore / 1000;
				num2 = (app->mShotCalculator->mReplayData->mReplayRawData.mScore / 100) % 10;
				num3 = (app->mShotCalculator->mReplayData->mReplayRawData.mScore / 10) % 10;
				num4 = (app->mShotCalculator->mReplayData->mReplayRawData.mScore ) % 10;

				starImage->resize(0.5f - ww * 1.95f, 0.03f  + adOffset, ww3, starH, 0.3f);
				starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

				starImage->resize(0.5f + ww * 1.25f, 0.03f  + adOffset, ww3, starH, 0.28f);
				starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

				starImage->resize(0.5f - ww * 1.95f - ww3, 0.03f + adOffset , ww3, starH, 0.26f);
				starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

				
				numberImages[num1]->resize(0.5f - ww * 1.25f, -0.005f + adOffset , ww, 0.2f, 0.24f);
				numberImages[num1]->render(engine::getInstance()->mRenderer->mScene->getCamera());

				numberImages[num2]->resize(0.5f - ww * 0.75f, -0.005f + adOffset , ww, 0.2f, 0.22f);
				numberImages[num2]->render(engine::getInstance()->mRenderer->mScene->getCamera());

				numberImages[num3]->resize(0.5f - ww * 0.25f, -0.005f  + adOffset, ww, 0.2f, 0.2f);
				numberImages[num3]->render(engine::getInstance()->mRenderer->mScene->getCamera());

				numberImages[num4]->resize(0.5f +  ww * 0.25f, -0.005f + adOffset , ww, 0.2f, 0.18f);
				numberImages[num4]->render(engine::getInstance()->mRenderer->mScene->getCamera());

				starImage->resize(0.5f + ww * 1.25f + ww3, 0.03f + adOffset , ww3, starH, 0.16f);
				starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

				starImage->resize(0.5f - ww * 1.95f - ww3 - ww3, 0.03f + adOffset , ww3, starH, 0.14f);
				starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

				starImage->resize(0.5f + ww * 1.25f + ww3 + ww3, 0.03f + adOffset , ww3, starH, 0.12f);
				starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());



			}

			if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 100 && app->mShotCalculator->mReplayData->mReplayRawData.mScore < 1000)
			{

				num2 = app->mShotCalculator->mReplayData->mReplayRawData.mScore / 100;
				num3 = (app->mShotCalculator->mReplayData->mReplayRawData.mScore / 10) % 10;
				num4 = (app->mShotCalculator->mReplayData->mReplayRawData.mScore ) % 10;

				if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 500)
				{
					starImage->resize(0.5f - ww * 1.7f, 0.03f + adOffset , ww3, starH, 0.3f);
					starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

					starImage->resize(0.5f + ww * 1.0f, 0.03f + adOffset , ww3, starH, 0.22f);
					starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());


				}

				if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 750)
				{

					starImage->resize(0.5f - ww * 1.7f - ww3, 0.03f  + adOffset, ww3, starH, 0.3f);
					starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());

					starImage->resize(0.5f + ww * 1.0f + ww3, 0.03f  + adOffset, ww3, starH, 0.22f);
					starImage->render(engine::getInstance()->mRenderer->mScene->getCamera());
				}

				numberImages[num2]->resize(0.5f - ww , -0.005f + adOffset , ww, 0.2f, 0.28f);
				numberImages[num2]->render(engine::getInstance()->mRenderer->mScene->getCamera());

				numberImages[num3]->resize(0.5f - ww * 0.5f, -0.005f  + adOffset, ww, 0.2f, 0.26f);
				numberImages[num3]->render(engine::getInstance()->mRenderer->mScene->getCamera());

				numberImages[num4]->resize(0.5f, -0.005f + adOffset , ww, 0.2f, 0.24f);
				numberImages[num4]->render(engine::getInstance()->mRenderer->mScene->getCamera());
			}

			if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 10 && app->mShotCalculator->mReplayData->mReplayRawData.mScore < 100)
			{

				num3 = (app->mShotCalculator->mReplayData->mReplayRawData.mScore / 10) ;
				num4 = (app->mShotCalculator->mReplayData->mReplayRawData.mScore ) % 10;


				numberImages[num3]->resize(0.5f - ww * 0.75f, -0.005f + adOffset , ww, 0.2f, 0.3f);
				numberImages[num3]->render(engine::getInstance()->mRenderer->mScene->getCamera());

				numberImages[num4]->resize(0.5f- ww * 0.25f, -0.005f + adOffset , ww, 0.2f, 0.28f);
				numberImages[num4]->render(engine::getInstance()->mRenderer->mScene->getCamera());
			}

			if (app->mShotCalculator->mReplayData->mReplayRawData.mScore > 0 && app->mShotCalculator->mReplayData->mReplayRawData.mScore < 10)
			{

				num4 = (app->mShotCalculator->mReplayData->mReplayRawData.mScore ) % 10;

				numberImages[num4]->resize(0.5f - ww * 0.5f, -0.005f + adOffset , ww, 0.2f, 0.3f);
				numberImages[num4]->render(engine::getInstance()->mRenderer->mScene->getCamera());
			}


			glDisable(GL_BLEND);  

		}
	}
}


void scoreBoard::load()
{

	float w = engine::getInstance()->mRenderer->mWidth;
	float h = engine::getInstance()->mRenderer->mHeight;

	float ww = (0.2 * h) / w;
	float ww3 = (0.15 * h) / w;
    
    float ww4 = (0.5 * h) / w;


	for (int i = 0; i < 10; i ++)
	{


		std::stringstream ss;

		ss << "assets/gui/images/";
		ss << i;
		ss << ".png";

		numberImages[i] = new image(0.0f, 0.0f, ww, 0.2, -0.8f);
		numberImages[i]->setTextureName(0, ss.str());       
		numberImages[i]->mColored = true;
		engine::getInstance()->mGuiManager->addComponent(numberImages[i]);
		numberImages[i]->mVisible = false;
	}

	starImage = new image(0.0f, 0.0f, ww3, 0.15f, -0.8f);
	starImage->setTextureName(0, "assets/gui/images/star.png"); 
	starImage->mColored = true;      
	engine::getInstance()->mGuiManager->addComponent(starImage);
	starImage->mVisible = false;
    
    
    
    
    strikeImage = new image(0.5f - ww4 * 0.5, -0.32f, ww4, 0.5f, -0.82f);
	strikeImage->setTextureName(0, "assets/gui/images/strike.png");
	engine::getInstance()->mGuiManager->addComponent(strikeImage);
	strikeImage->mVisible = false;

	meterImage = new image(0.0f, 0.0f, ww, 0.2f, -0.8f);
	meterImage->setTextureName(0, "assets/gui/images/m.png");
	meterImage->mColored = true;
	engine::getInstance()->mGuiManager->addComponent(meterImage);
	meterImage->mVisible = false;

	dotImage = new image(0.0f, 0.0f, ww, 0.2f, -0.8f);
	dotImage->setTextureName(0, "assets/gui/images/dot.png");
	dotImage->mColored = true;
	engine::getInstance()->mGuiManager->addComponent(dotImage);
	dotImage->mVisible = false;

}
