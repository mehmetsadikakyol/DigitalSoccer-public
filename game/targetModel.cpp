
#include "targetModel.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"


targetModel::targetModel()
{	
	mPos.set(2.0, 1.0, 53.0);
	
	mAngle = 0.0f;
	
	mScale = 1.0f;
}
	 
void targetModel::update()
{
	
	
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	
	
	
	if (app->mGameStatus == footballCraftApp::ShotStartedStatus || app->mGameStatus == footballCraftApp::ReplayStartedStatus)
	{
		
		float index = app->mShotLifeTime * 100.0f;
		int first = (int)index;
		if (first > app->mShotCalculator->mReplayData->mTargetIndex && app->mShotCalculator->mTargetHitted)
		{
			mAngle += engine::getInstance()->mRenderer->mDeltaTime * 5.0f;
		}
	}
	else
	{
		mAngle = 0.0f;
	}
		
	    
	matrix mat;
	
	
	mat.rotateX(mAngle);
	
	mat.m[12] = mPos.x;
	mat.m[13] = mPos.y;
	mat.m[14] = mPos.z;
	
	
	    
	mat.m[0] *= mScale;
	mat.m[1] *= mScale;
	mat.m[2] *= mScale;
	mat.m[4] *= mScale;
	mat.m[5] *= mScale;
	mat.m[6] *= mScale;
	mat.m[8] *= mScale;
	mat.m[9] *= mScale;
	mat.m[10] *= mScale;
	
	   	   	 
	mTargetModel->setTransform(mat);
}
	
void targetModel::render()
{
	mTargetModel->render(engine::getInstance()->mRenderer->mScene->getCamera(),
		engine::getInstance()->mRenderer->mScene->mLightDirection,
		engine::getInstance()->mRenderer->mScene->mAmbient, 
		engine::getInstance()->mRenderer->mScene->mLightColor);
}
	
void targetModel::load()
{
	mTargetModel = modelLoader::load("assets/models/target.MSA");
	engine::getInstance()->mRenderer->mScene->addModel(mTargetModel);
	mTargetModel->getMesh(0)->mTwoSided = true;
	mTargetModel->getMesh(0)->mLightingEnable = false;

}
