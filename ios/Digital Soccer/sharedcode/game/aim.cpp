#include "aim.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"


aim::aim()
{

} 

matrix aim::calculateTransform(float x, float y, float scfdLenght, vec3 ballPos)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	float angle = atan2(ballPos.x, (scfdLenght / 2.0f) - ballPos.z);
	
	matrix mat;
	mat.rotateY(angle);  
	
	float sinAim = (-x ) / 90.0f;
	bool caseN = false;
	if (sinAim < -1.0f)
	{
		sinAim = -(2.0f + sinAim);
		caseN = true;
	}
	if (sinAim > 1.0f)
	{
		sinAim = -(-2.0f + sinAim);
		caseN = true;
	}
	
	float cosAim = sqrt(mathUtil::abs(1.0 - sinAim * sinAim));
	if (caseN)
	{
		cosAim *= -1.0f;
	}

	
	
	float sinAimY = y / 90.0f;
	float cosAimY = sqrt(1.0 - sinAimY * sinAimY);
	
	float offsetX = cosAimY * sinAim * 0.12f + sin(angle) * (app->mBall->mDepthOffset);
	float offsetZ = -(cosAimY * cosAim * 0.12f - cos(angle) * (app->mBall->mDepthOffset));
	
	float offsetX2 = cos(angle - mathUtil::degreesToRadians(app->mSign->mSignYawAngle)) * offsetX - sin(angle - mathUtil::degreesToRadians(app->mSign->mSignYawAngle)) * offsetZ;
	float offsetZ2 = cos(angle - mathUtil::degreesToRadians(app->mSign->mSignYawAngle)) * offsetZ + sin(angle - mathUtil::degreesToRadians(app->mSign->mSignYawAngle)) * offsetX;

	mat.m[12] = ballPos.x + offsetX2;   
	mat.m[13] = ballPos.y + sinAimY * 0.12f + app->mBall->mHeightOffset;
	mat.m[14] = ballPos.z + offsetZ2;
	
	/*mat.m[12] = ballPos.x + cos(mathUtil::degreesToRadians(mAimOffsetY)) * sin(angle + mathUtil::degreesToRadians(-mAimOffsetX)) * 0.11f ;       
	mat.m[13] = ballPos.y + sin(mathUtil::degreesToRadians(mAimOffsetY)) * 0.11f;
	mat.m[14] = ballPos.z - cos(mathUtil::degreesToRadians(mAimOffsetY)) * cos(angle + mathUtil::degreesToRadians(-mAimOffsetX)) * 0.11f;
	*/

	return mat;
}

void aim::update(float scfdLenght, vec3 ballPos)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	
	matrix mat = calculateTransform(mAimOffsetX, mAimOffsetY, scfdLenght, ballPos);


	mAimModel->setTransform(mat);
}

void aim::render()
{
	mAimModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);


	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	if (app->mGameMode == footballCraftApp::TutorialMode && app->mGameStatus == footballCraftApp::ShotDecideStatus)
	if (app->mCurrentTutorialStatus == footballCraftApp::TutorialStatusBallPoint)
	{
		int itime = app->mGameModeManager->mTutorialTimer * 2;

		if (itime % 2 == 0)
		{
			mAimModel->setTransform(mSecondaryMat);
			mAimModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);
		}
	}
}

void aim::load()
{
	mAimModel = modelLoader::load("assets/models/aimplane.MSA");
	mAimModel->getMesh(0)->setTextureName(0, "assets/textures/aim.png");
	mAimModel->getMesh(0)->mLightingEnable = false;
	mAimModel->getMesh(0)->mDisableDepth = true;
	engine::getInstance()->mRenderer->mScene->addModel(mAimModel);
	
}
