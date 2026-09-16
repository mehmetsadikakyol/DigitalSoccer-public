
#include "ball.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Graphics/shaderDB.h"
#include "footballCraftApp.h"
#include "../msA/Physics/collisionTester.h"
#include <sstream>



ball::ball()
{
	mRadius = 0.12f;
	mHeightOffset = 0.0f;
	mDepthOffset = 0.0;
	//maybe for freekicks
	//mHeightOffset = 1.3f;
	//mDepthOffset = 4.0;
	
	mPreviousDifLen = 0.0f;
	mBallWayIndex = 0;
    verticalSpeed = 0.0;

}

void ball::load()
{
	mBallModel = modelLoader::load("assets/models/ballINDEXED.MSA");
	mBallModel->getMesh(0)->setProgramSource(shaders::mVertexShaderBallModern, shaderDB::getPostEffectedSource(shaders::mFragmentShaderBallModern), 3);
	engine::getInstance()->mRenderer->mScene->addModel(mBallModel);

	mBallWayEffect = new dynamicModelBasement;
	mBallWayEffect->setTextureName(0, "assets/textures/ballwaystrike.png");
	mBallWayEffect->mColored = true;
	mBallWayEffect->setBlendType(BlendType_ONE);

}

void ball::render()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	mBallModel->getMesh(0)->setTexture(0, mBalltextures[app->mPlayer->mBallType]);

	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();
	mBallModel->getMesh(0)->activateProgram();
	glUniform3f(uEyePos, cam->mPosition.x, cam->mPosition.y, cam->mPosition.z);

	mBallModel->render(cam, engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);

} 


void ball::renderBallWay()
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	if (app->mGameStatus != footballCraftApp::InitStatus && app->mGameStatus != footballCraftApp::MenuStatus && app->mGameStatus != footballCraftApp::LoadingStatus)
	{
			
		if (app->mGameStatus == footballCraftApp::ShotStartedStatus || app->mGameStatus == footballCraftApp::ReplayStartedStatus)
		{	
			
			if (mBallWayIndex <= 1 || mBallWayIndex >= app->mShotCalculator->mReplayData->mBallWayList.size() - 1)
				return;
				
			

			
			camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();
			matrix matProj = cam->getProjectionMatrix() * cam->getViewMatrix();
			matrix inverseMatProj = matProj.getRealInverse();

			int GWAYLEN = 60; // was 40

			int len = GWAYLEN;

			int finishlen = (mBallWayIndex - (app->mShotCalculator->mReplayData->mTargetIndex)) / 3;
			if (finishlen < 0)
				finishlen = 0;
			if (finishlen > GWAYLEN)
				finishlen = GWAYLEN;

			vec3 speed =  mCurrentBallPos - mBallPreviousPos;
			float speedlen = speed.length() / renderer::getInstance()->mDeltaTime;
			//speedlen = (10.0f - speedlen) * 4.0f;


			if (speedlen < 0)
				speedlen = 0;
			if (speedlen > GWAYLEN)
				speedlen = GWAYLEN;
			
			float totallen = /*speedlen +*/ finishlen;

			if (totallen < 0)
				totallen = 0;
			if (totallen > GWAYLEN)
				totallen = GWAYLEN;

			len -= totallen;
			
			

			int start = mBallWayIndex - len;
			if (start < 0)
			{
				start = 0;
			}


			vec3 nextp1;
			vec3 nextp2;
			for (int i = mBallWayIndex; i > start; i--)
			{
				int index = mBallWayIndex - i;
				vec3 current;
				vec3 previous;
			
			
				current.x = (1.0f - mCurrentRatio) * app->mShotCalculator->mReplayData->mBallWayList[i].m[12] + mCurrentRatio * app->mShotCalculator->mReplayData->mBallWayList[i + 1].m[12];
				current.y = (1.0f - mCurrentRatio) * app->mShotCalculator->mReplayData->mBallWayList[i].m[13] + mCurrentRatio * app->mShotCalculator->mReplayData->mBallWayList[i + 1].m[13];
				current.z = (1.0f - mCurrentRatio) * app->mShotCalculator->mReplayData->mBallWayList[i].m[14] + mCurrentRatio * app->mShotCalculator->mReplayData->mBallWayList[i + 1].m[14];

				previous.x = (1.0f - mCurrentRatio) * app->mShotCalculator->mReplayData->mBallWayList[i - 1].m[12] + mCurrentRatio * app->mShotCalculator->mReplayData->mBallWayList[i].m[12];
				previous.y = (1.0f - mCurrentRatio) * app->mShotCalculator->mReplayData->mBallWayList[i - 1].m[13] + mCurrentRatio * app->mShotCalculator->mReplayData->mBallWayList[i].m[13];
				previous.z = (1.0f - mCurrentRatio) * app->mShotCalculator->mReplayData->mBallWayList[i - 1].m[14] + mCurrentRatio * app->mShotCalculator->mReplayData->mBallWayList[i].m[14];

				if (i == 1)
				{
					previous.x = app->mShotCalculator->mReplayData->mBallWayList[i - 1].m[12];
					previous.y = app->mShotCalculator->mReplayData->mBallWayList[i - 1].m[13];
					previous.z = app->mShotCalculator->mReplayData->mBallWayList[i - 1].m[14];

				}
				
				vec3 dir = current - previous;
				dir.normalize();
				

				vec3 viewDir = cam->mPosition - current;
				viewDir.normalize();

				vec3 side1;
				if (dir * viewDir != 0.0f)
				{
					side1 = dir ^ viewDir;
					side1.normalize();
				}
				else
				{
					side1.set(1,0,0);
				}

			
				vec3 side2 = vec3(-side1.x, -side1.y, -side1.z);
					

				float reducement = (float)(len - index) / (float)len;
				
				float offset = mRadius;

				offset *= (0.1 + reducement * 1.15);
				
				

				vec3 p1 = vec3(current.x + offset * side1.x, current.y + offset * side1.y, current.z + offset * side1.z);
				vec3 p2 = vec3(current.x + offset * side2.x, current.y + offset * side2.y, current.z + offset * side2.z);
				
				vec3 p4 = vec3(previous.x + offset * side1.x, previous.y + offset * side1.y, previous.z + offset * side1.z);
				vec3 p3 = vec3(previous.x + offset * side2.x, previous.y + offset * side2.y, previous.z + offset * side2.z);
				
			
				

				if (i != mBallWayIndex)
				{
					p1 = nextp1;
					p2 = nextp2;
				}
				
				nextp1 = p4;
				nextp2 = p3;

				mBallWayEffect->setPoint(0, p1);
				mBallWayEffect->setPoint(1, p2);
				mBallWayEffect->setPoint(2, p3);
				mBallWayEffect->setPoint(3, p4);

				mBallWayEffect->setEffectColor(vec4(1,1,1, reducement * 0.45 + 0.15));
				mBallWayEffect->render(renderer::getInstance()->mScene->getCamera());
				
			}
			       
		}
	}
	
	
	
} 
void ball::renderShadow()
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	matrix matShdw; 
	matShdw.makeIdentity();
	matShdw.scale(1.5f);
	matShdw.m[12] =  mBallModel->getTransform().m[12];
	matShdw.m[13] = 0.01f;
	matShdw.m[14] = mBallModel->getTransform().m[14];
	app->mPlayerGraphics->mShadowModel->setTransform(matShdw);
	
	

	if (app->mGameStatus != footballCraftApp::InitStatus && app->mGameStatus != footballCraftApp::MenuStatus && app->mGameStatus != footballCraftApp::LoadingStatus)
	{
		app->mPlayerGraphics->mShadowModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);
	}
} 

void ball::update()
{
	
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
    float ratio = (float)((float)engine::getInstance()->mRenderer->mWidth / (float)engine::getInstance()->mRenderer->mHeight) ;
	


	if (app->mGameStatus == footballCraftApp::MenuStatus)
	{
       
		
		matrix mat;
	

		float time = app->mPlayer->mAnimationTime;
		float tfact = 0.0f;
		float offfact = 0.06f;
		if (time >= 161 && time < 169)
		{
			tfact = (time - 161) / 8.0f;
			mat.rotateX(mathUtil::degreesToRadians(-40.0f  * tfact * 2.2f));
		}
		else if (time >= 169 && time < 179)
		{
			tfact = (179 - time) / 10.0f;
			mat.rotateX(mathUtil::degreesToRadians(-40.0f  * tfact * 2.2f));
		}
		else if (time >= 182 && time < 187)
		{
			tfact = (time - 182) / 5.0f;
			mat.rotateX(mathUtil::degreesToRadians(-10.0f  * tfact * 2.2f));
			offfact = 0.015f;
		}
		else if (time >= 187 && time < 198)
		{
			tfact = 1.0f;
			mat.rotateX(mathUtil::degreesToRadians(-10.0f  * tfact * 2.2f));
			offfact = 0.015f;
		}
		else if (time >= 198 && time < 202)
		{
			tfact = (202 - time) / 4.0f;
			mat.rotateX(mathUtil::degreesToRadians(-10.0f  * tfact * 2.2f));
			offfact = 0.015f;
		}
		
		float offset = sin(mathUtil::degreesToRadians((10.0f * ratio * 14.0f) / 50.0f)) * 3.8f;

		mat.m[12] = 0.1f;
		mat.m[13] = 0.096f;
		mat.m[14] = (-0.175f + tfact * offfact) * 2.8f;

		mat.scale(0.8);

		
		mBallModel->setTransform(mat);
	}
	else if (app->mGameStatus == footballCraftApp::ShotStartedStatus || app->mGameStatus == footballCraftApp::ReplayStartedStatus)
	{
		float index = app->mShotLifeTime * 100.0f;
		int first = (int)index;
		mCurrentRatio= (index - (float) first);
		int second = (first + 1) ;
		
		mBallWayIndex = index;
		
		
		if (mGoalEffectTimer > 0.0f)
		{
			mGoalEffectTimer -= renderer::getInstance()->mDeltaTime;
			if (mGoalEffectTimer < 0.0f)
			{
				mGoalEffectTimer = -1.0f;
				if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1000)
					engine::getInstance()->mSoundManager->playSound(8);
				else
					engine::getInstance()->mSoundManager->playSound(9);

			}
		}
		
		if (first > app->mShotCalculator->mReplayData->mFirstDirekIndex && app->mShotCalculator->mReplayData->mDirek > 0)
		{
				if (!app->mActionSoundPlayed2)
				{
					engine::getInstance()->mSoundManager->playSound(3);
					app->mActionSoundPlayed2 = true;
				}
		}
		
		

		if (first > app->mShotCalculator->mReplayData->mTargetIndex && ( mCurrentBallPos.z > 50.0f || app->mShotCalculator->mReplayData->mShotEndRegion != SoccerGoalRegion))
		{

    	
    		if ((app->mShotCalculator->mReplayData->mShotEndRegion == SoccerFieldOutRegion && app->mGameMode != footballCraftApp::HitTargetsMode) ||
    			(!app->mShotCalculator->mTargetHitted && app->mGameMode == footballCraftApp::HitTargetsMode))
			{
				
				if (!app->mActionSoundPlayed)
				{
					engine::getInstance()->mSoundManager->playSound(5);		
					app->mActionSoundPlayed = true;
				}	
				
			}
			if ((app->mShotCalculator->mReplayData->mShotEndRegion == SoccerGoalRegion && app->mGameMode != footballCraftApp::HitTargetsMode) ||
    			(app->mShotCalculator->mTargetHitted && app->mGameMode == footballCraftApp::HitTargetsMode))
			{
				
				
				if (!app->mActionSoundPlayed )
				{
					if (app->mReplayManager->mGoodGoalReplayFinished && !app->mReplayStoppedByUser)
					engine::getInstance()->mSoundManager->playSound(4);	
					if (app->mGameMode != footballCraftApp::HitTargetsMode && app->mGameStatus != footballCraftApp::ReplayStartedStatus)
					mGoalEffectTimer = 0.4f;					
					app->mActionSoundPlayed = true;
				}
				
			}
		}		
		if(first > app->mShotCalculator->mReplayData->mBallWayList.size() - 1)
			first = app->mShotCalculator->mReplayData->mBallWayList.size() - 1;

		if(second > app->mShotCalculator->mReplayData->mBallWayList.size() - 1)
			second = app->mShotCalculator->mReplayData->mBallWayList.size() - 1;

		matrix mat;

		for (int l = 0; l < 16; l++)
		{
			mat.m[l] = (1.0f - mCurrentRatio) * app->mShotCalculator->mReplayData->mBallWayList[first].m[l]+ (mCurrentRatio) * app->mShotCalculator->mReplayData->mBallWayList[second].m[l];
		}
        
        mBallPreviousPos = mCurrentBallPos;

		mCurrentBallPos.x = mat.m[12];
		mCurrentBallPos.y = mat.m[13];
		mCurrentBallPos.z = mat.m[14];
		

		mBallModel->setTransform(mat);
        
        if (index > 0 && index < app->mShotCalculator->mReplayData->mTargetIndex && app->mGameStatus == footballCraftApp::ShotStartedStatus)
		{
			 float timeLen = (float)app->mShotCalculator->mReplayData->mTargetIndex / 100.0f;
             vec3 bPos;
             bPos.x = app->mShotCalculator->mReplayData->mBallWayList[0].m[12];
             bPos.y = app->mShotCalculator->mReplayData->mBallWayList[0].m[13];
             bPos.z = app->mShotCalculator->mReplayData->mBallWayList[0].m[14];
            
            
            
             float angle = atan2(bPos.x, (app->mSoccerField->mSoccerFieldLenght / 2.0f) - bPos.z);
             
             vec3 dist = bPos - mCurrentBallPos;
             dist.y = 0.0;
             float distLen = dist.length() * 0.5 ;

		
             vec3 from, to, up;
             from.x =  bPos.x + sin(angle) * 8.0f  - sin(angle) * distLen;
             from.y =  2.1f + app->mShotLifeTime * (0.5 / timeLen);
             from.z =  bPos.z - cos(angle) * 8.0f  + cos(angle) * distLen;
             
             to.x =  bPos.x - sin(angle) * distLen;
             to.y =  1.4f + app->mShotLifeTime * (0.25 / timeLen);
             to.z =  bPos.z + cos(angle) * distLen;
         

             engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z, 
				 to.x, to.y, to.z,
				  0,1,0);
            if (app->mGameStatus == footballCraftApp::ShotStartedStatus)
            {
            	 engine::getInstance()->mRenderer->mSuperSlowMotion = false;
			 if (app->mShotCalculator->mReplayData->mReplayRawData.mScore >= 1250 && abs(app->mShotCalculator->mReplayData->mTargetIndex - index) < 35)
                engine::getInstance()->mRenderer->mSuperSlowMotion = true;
            }
    
		}
		

		if (index >= app->mShotCalculator->mReplayData->mFirstTouchSoccerGoalIndex && app->mShotCalculator->mReplayData->mFirstTouchSoccerGoalIndex != -1)
		{
			app->mSoccerField->mNetAnimationTime += engine::getInstance()->mRenderer->mDeltaTime;
		}

		 

		app->mShotLifeTime += engine::getInstance()->mRenderer->mDeltaTime;
		
        
        
	}
	
	else if(app->mGameStatus == footballCraftApp::ShotDecideStatus || app->mGameStatus == footballCraftApp::ShotWatchStatus)
	{
		float angle = atan2(mBallPos.x, (app->mSoccerField->mSoccerFieldLenght / 2.0f) - mBallPos.z);

		matrix mat;
		mat.makeIdentity();
	
		mat.m[12] = mBallPos.x + sin(angle) * mDepthOffset;  
		mat.m[13] = mBallPos.y + mHeightOffset;
		mat.m[14] = mBallPos.z - cos(angle) * mDepthOffset;
		mBallModel->setTransform(mat);
	}
	
	

	else if(app->mGameStatus != footballCraftApp::MenuStatus)
	{
		matrix mat;
		mat.makeIdentity();
		mat.m[12] = mBallPos.x;
		mat.m[13] = mBallPos.y;
		mat.m[14] = mBallPos.z;
		mBallModel->setTransform(mat);
	}
	

}

