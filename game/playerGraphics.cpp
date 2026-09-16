
#include "playerGraphics.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Graphics/shaderDB.h"
#include "../msA/Util/profileRepository.h"
#include "../msA/Util/vec3.h"
#include "footballCraftApp.h"



bool testphymodel = false;

std::string gAnimationFileNames[] =
{
	"assets/animations/pl_offensive_idle.anm", 
	"assets/animations/pl_idle_1.anm",
	"assets/animations/pl_idle_2.anm",	
	"assets/animations/pl_kick_right.anm",
	"assets/animations/pl_kick_left.anm",
	"assets/animations/pl_penalty_kick_right.anm",
	"assets/animations/pl_penalty_kick_left.anm",	
	"assets/animations/pl_jump.anm",
	"assets/animations/pl_victory_1.anm",
	"assets/animations/pl_victory_2.anm",
	"assets/animations/pl_defeat_1.anm",
	"assets/animations/pl_defeat_2.anm",
	"assets/animations/gk_idle_1.anm",
	"assets/animations/gk_move_left.anm",
	"assets/animations/gk_move_right.anm",
	"assets/animations/gk_save_down.anm",
	"assets/animations/gk_save_up.anm",
	"assets/animations/gk_save_left_up.anm",
	"assets/animations/gk_save_right_up.anm",
	"assets/animations/gk_save_left_down.anm",
	"assets/animations/gk_save_right_down.anm",
	"assets/animations/gk_save_left_middle.anm",
	"assets/animations/gk_save_right_middle.anm",
	"assets/animations/gk_block.anm",
	"assets/animations/gk_move_left_half.anm",
	"assets/animations/gk_move_right_half.anm",
	"assets/animations/pl_idle_1.anm", //1.75 geri
	
}; 



playerGraphics::playerGraphics()
{

	mPosRefIndex = 332;
	mHairVertedId = 11301;
	mLeftHandVertedId = 4455;
	mRightHandVertedId = 1233;
	mReadyForRender = true;

	bitmapTypes = new bitmapInterface;
	bitmapParts1 = new bitmapInterface;
	bitmapParts2 = new bitmapInterface;
	bitmapDetail = new bitmapInterface;
	bitmapSpecular = new bitmapInterface;

	if (profileRepository::getDeviceQuality() == 0)
	{
		bitmapParts1->load("assets/textures/parts.png");
		bitmapParts2->load("assets/textures/parts2.png");
		bitmapTypes->load("assets/textures/types.png");
		bitmapDetail->load("assets/textures/soccerplayer.png");
	}
	else
	{
		bitmapParts1->load("assets/textures/parts_half.png");
		bitmapParts2->load("assets/textures/parts2_half.png");
		bitmapTypes->load("assets/textures/types_half.png");
		bitmapDetail->load("assets/textures/soccerplayer.png");
	}
	bitmapSpecular->load("assets/textures/player_specular.jpg");

	defTexture = bitmapDetail->getCopy();
	
}



void playerGraphics::render(playerData* pData)
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	if (! mReadyForRender || app->mGameStatus == footballCraftApp::InitStatus || app->mGameStatus == footballCraftApp::LoadingStatus)
		return;

	mPlayerModel->getMesh(0)->setActiveAnimationId(pData->mActiveAnimation);
	mPlayerModel->getMesh(0)->setAnimationTime(pData->mAnimationTime);
	mPlayerModel->getMesh(0)->setAnimationState(pData->mActiveAnimationState);

	if (pData->mSecondAnimation >= 0)
	{
		animationSet *anset1 = mPlayerModel->getAnimation(pData->mActiveAnimation);
		animationSet *anset2 = mPlayerModel->getAnimation(pData->mSecondAnimation);

		anset1->computeActiveTransforms(anset2, pData->mAnimationRatio);
	}
	else if (pData->mActiveAnimationState != transformable::PAUSE)
	{
		if (!app->mGamePaused)
		{
			mPlayerModel->getMesh(0)->advanceAnimation(renderer::getInstance()->mDeltaTime);
			pData->mAnimationTime = mPlayerModel->getMesh(0)->getAnimationTime();
		}

		animationSet *anset1 = mPlayerModel->getAnimation(pData->mActiveAnimation);
		anset1->computeActiveTransforms(pData->mAnimationTime);
	}
	else
	{
		animationSet *anset1 = mPlayerModel->getAnimation(pData->mActiveAnimation);
		anset1->computeActiveTransforms(pData->mAnimationTime);
	}

	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();

	int addoffset = 40;
	if (pData->mHairType == 3 || pData->mHairType == 0)
		addoffset = 20;

	//matrix temp;
	//temp.rotateY(mathUtil::degreesToRadians(180));
	mPlayerModel->setTransform(pData->mCurrentTransform);


	if (pData->mPlayerType == UserPlayer || pData->mPlayerType == GoalKeeper || pData->mPlayerType == MultiPlayer )
	{
		if (pData->mPlayerType == GoalKeeper)
		{
			{ // render left glove
				animationSet* anSetGk = mPlayerModel->getAnimation(mPlayerModel->getMesh(0)->getActiveAnimationId());
				if (anSetGk != NULL)
				{
					float* transforms = anSetGk->getActiveTransforms();

					matrix mat;
					for (int i = 0; i < 16; i++)
					{
						mat.m[i] = transforms[13 * 16 + i]; // 13uncu kemik sol el
					}


					mLeftGloveModel->setTransform(mPlayerModel->getTransform()* mat);
					mLeftGloveModel->render(cam, engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);

				}


			}
			{ // render right glove
				animationSet* anSetGk = mPlayerModel->getAnimation(mPlayerModel->getMesh(0)->getActiveAnimationId());
				if (anSetGk != NULL)
				{
					float* transforms = anSetGk->getActiveTransforms();

					matrix mat;
					for (int i = 0; i < 16; i++)
					{
						mat.m[i] = transforms[9 * 16 + i]; // 13uncu kemik sag el
					}


					mRightGloveModel->setTransform(mPlayerModel->getTransform()* mat);
					mRightGloveModel->render(cam, engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);

				}


			}
		}
		mPlayerModel->getMesh(0)->setTexture(0, bitmapDetail->mTexture);
		if (pData->mPlayerType == UserPlayer)
			mPlayerModel->getMesh(0)->setTexture(1, mDynamicTexture);	
		else if (pData->mPlayerType == MultiPlayer)
			mPlayerModel->getMesh(0)->setTexture(1, mDynamicRivalTexture); 
		else if (pData->mPlayerType == GoalKeeper)
			mPlayerModel->getMesh(0)->setTexture(1, mDynamicTextureGoalKeeper);		

		mPlayerModel->getMesh(0)->setTexture(3, bitmapParts1->mTexture);
		mPlayerModel->getMesh(0)->setTexture(4, bitmapParts2->mTexture);
		mPlayerModel->getMesh(0)->setTexture(5, bitmapTypes->mTexture);
		mPlayerModel->getMesh(0)->setTexture(6, bitmapSpecular->mTexture);

		mPlayerModel->getMesh(0)->mTextureCount = 7;

		mPlayerModel->getMesh(0)->setProgramObject(mDynamicProgram);

		mPlayerModel->getMesh(0)->activateProgram();

		glUniform3f(uEyePos, cam->mPosition.x, cam->mPosition.y, cam->mPosition.z);

		if (pData->mShirtType == 0 || pData->mShirtType == 1)
		{
			glUniform3f(uShirtType1, 1.0, 0.0, 0.0);
			glUniform3f(uShirtType2, 0.0, 0.0, 0.0);
		}
		if (pData->mShirtType == 2)
		{
			glUniform3f(uShirtType1, 0.0, 1.0, 0.0);
			glUniform3f(uShirtType2, 0.0, 0.0, 0.0);
		}
		if (pData->mShirtType == 3)
		{
			glUniform3f(uShirtType1, 0.0, 0.0, 1.0);
			glUniform3f(uShirtType2, 0.0, 0.0, 0.0);
		}
		if (pData->mShirtType == 4)
		{
			glUniform3f(uShirtType1, 0.0, 0.0, 0.0);
			glUniform3f(uShirtType2, 1.0, 0.0, 0.0);
		}
		if (pData->mShirtType == 5)
		{
			glUniform3f(uShirtType1, 0.0, 0.0, 0.0);
			glUniform3f(uShirtType2, 0.0, 1.0, 0.0);
		}

		if (pData->mShortType == 0 || pData->mShortType == 1)
		{
			glUniform3f(uShortType1, 1.0, 0.0, 0.0);			
		}
		if (pData->mShortType == 2)
		{
			glUniform3f(uShortType1, 0.0, 1.0, 0.0);			
		}
		if (pData->mShortType == 3)
		{
			glUniform3f(uShortType1, 0.0, 0.0, 1.0);	
		}



		glUniform3f(uShirtColor1,(float)pData->mShirtColor1.x / 255.0f,(float)pData->mShirtColor1.y / 255.0f,(float)pData->mShirtColor1.z / 255.0f);
		glUniform3f(uShirtColor3,(float)pData->mShirtColor3.x / 255.0f,(float)pData->mShirtColor3.y / 255.0f,(float)pData->mShirtColor3.z / 255.0f);
		if (pData->mShirtType == 0)
			glUniform3f(uShirtColor2,(float)pData->mShirtColor1.x / 255.0f,(float)pData->mShirtColor1.y / 255.0f,(float)pData->mShirtColor1.z / 255.0f);
		else
			glUniform3f(uShirtColor2,(float)pData->mShirtColor2.x / 255.0f,(float)pData->mShirtColor2.y / 255.0f,(float)pData->mShirtColor2.z / 255.0f);


		glUniform3f(uShortColor1,(float)pData->mShortColor1.x / 255.0f,(float)pData->mShortColor1.y / 255.0f,(float)pData->mShortColor1.z / 255.0f);
		if (pData->mShortType == 0)
			glUniform3f(uShortColor2,(float)pData->mShortColor1.x / 255.0f,(float)pData->mShortColor1.y / 255.0f,(float)pData->mShortColor1.z / 255.0f);
		else
			glUniform3f(uShortColor2,(float)pData->mShortColor2.x / 255.0f,(float)pData->mShortColor2.y / 255.0f,(float)pData->mShortColor2.z / 255.0f);


		glUniform3f(uSockColor1,(float)pData->mSockColor1.x / 255.0f,(float)pData->mSockColor1.y / 255.0f,(float)pData->mSockColor1.z / 255.0f);
		if (pData->mSockType == 0)
			glUniform3f(uSockColor2,(float)pData->mSockColor1.x / 255.0f,(float)pData->mSockColor1.y / 255.0f,(float)pData->mSockColor1.z / 255.0f);
		else
			glUniform3f(uSockColor2,(float)pData->mSockColor2.x / 255.0f,(float)pData->mSockColor2.y / 255.0f,(float)pData->mSockColor2.z / 255.0f);

		

		if (pData->mSkinType == 0)
			glUniform3f(uSkinColor1, 1.3, 1.3, 1.3);
		else if (pData->mSkinType == 1)
			glUniform3f(uSkinColor1, 1.15, 1.15, 1.15);
		else if (pData->mSkinType == 2)
			glUniform3f(uSkinColor1, 1.0, 1.0, 1.0);
		else if (pData->mSkinType == 3)
			glUniform3f(uSkinColor1, 0.8, 0.8, 0.8);
		else if (pData->mSkinType == 4)
			glUniform3f(uSkinColor1, 0.6, 0.6, 0.6);

		if (pData->mHairType == 1)
			glUniform3f(uHairColor1, (float)pData->mHairColor1.x / 300.0f,(float)pData->mHairColor1.y / 300.0f,(float)pData->mHairColor1.z / 300.0f);
		else
			glUniform3f(uHairColor1, (float)(pData->mHairColor1.x + addoffset) / 200.0f,(float)(pData->mHairColor1.y + addoffset) / 200.0f,(float)(pData->mHairColor1.z + addoffset) / 200.0f);


		if (pData->mShoeType == 0)
			glUniform3f(uShoeColor1, 0.5, 0.5, 0.5);
		else if (pData->mShoeType == 1)
			glUniform3f(uShoeColor1, 0.1, 0.3, 0.5);	
		else if (pData->mShoeType == 2)
			glUniform3f(uShoeColor1, 1.0, 0.175, 0.14);	
		else if (pData->mShoeType == 3)
			glUniform3f(uShoeColor1, 0.9, 0.9, 1.0);						
		else if (pData->mShoeType == 4)
			glUniform3f(uShoeColor1, 1.1, 0.82, 0.25);

		
	
		if (!testphymodel)
			mPlayerModel->render(cam, engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);
		else
		{
			mGoalKeeperPhyModel->getMesh(0)->setActiveAnimationId(pData->mActiveAnimation);
			mGoalKeeperPhyModel->getMesh(0)->setAnimationTime(pData->mAnimationTime);
			mGoalKeeperPhyModel->getMesh(0)->setAnimationState(pData->mActiveAnimationState);

			mGoalKeeperPhyModel->setTransform(pData->mCurrentTransform);
			mGoalKeeperPhyModel->render(cam, engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);
		}
	

	}
	else
	{
		
			mPlayerModel->getMesh(0)->setTexture(0, defTexture->mTexture);	
			

			mPlayerModel->getMesh(0)->setTexture(1, bitmapParts2->mTexture);

			mPlayerModel->getMesh(0)->mTextureCount = 2;

			mPlayerModel->getMesh(0)->setProgramObject(mDefenderStaticProgram);

			mPlayerModel->getMesh(0)->activateProgram();

			glUniform3f(uEyePosEx3, cam->mPosition.x, cam->mPosition.y, cam->mPosition.z);


			if (pData->mSkinType == 0)
				glUniform3f(uSkinColorEx3, 1.3, 1.3, 1.3);
			else if (pData->mSkinType == 1)
				glUniform3f(uSkinColorEx3, 1.15, 1.15, 1.15);
			else if (pData->mSkinType == 2)
				glUniform3f(uSkinColorEx3, 1.0, 1.0, 1.0);
			else if (pData->mSkinType == 3)
				glUniform3f(uSkinColorEx3, 0.8, 0.8, 0.8);
			else if (pData->mSkinType == 4)
				glUniform3f(uSkinColorEx3, 0.6, 0.6, 0.6);


			if (pData->mHairType == 1)
				glUniform3f(uHairColorEx3, (float)pData->mHairColor1.x / 300.0f,(float)pData->mHairColor1.y / 300.0f,(float)pData->mHairColor1.z / 300.0f);
			else
				glUniform3f(uHairColorEx3, (float)(pData->mHairColor1.x + addoffset) / 200.0f,(float)(pData->mHairColor1.y + addoffset) / 200.0f,(float)(pData->mHairColor1.z + addoffset) / 200.0f);

            if (!testphymodel)
				mPlayerModel->render(cam, engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);
			else
			{
				mDefenderPhyModel->getMesh(0)->setActiveAnimationId(pData->mActiveAnimation);
				mDefenderPhyModel->getMesh(0)->setAnimationTime(pData->mAnimationTime);
				mDefenderPhyModel->getMesh(0)->setAnimationState(pData->mActiveAnimationState);

				mDefenderPhyModel->setTransform(pData->mCurrentTransform);
				mDefenderPhyModel->render(cam, engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);
			}
	}

	if (pData->mHairType != 0)
	{
		animationSet* anSetGk = mPlayerModel->getAnimation(mPlayerModel->getMesh(0)->getActiveAnimationId());
		if (anSetGk != NULL)
		{
			float* transforms = anSetGk->getActiveTransforms();

			matrix mat;
			for (int i = 0; i < 16; i++)
			{
				mat.m[i] = transforms[2 * 16 + i]; //2nci kemik kafa
			}

			mHairModels[pData->mHairType - 1]->getMesh(0)->activateProgram();

			glUniform3f(uHairEyePos, cam->mPosition.x, cam->mPosition.y, cam->mPosition.z);
			glUniform3f(uHairColor1forExtraModel, (float)(pData->mHairColor1.x + addoffset) / 200.0f,(float)(pData->mHairColor1.y + addoffset) / 200.0f,(float)(pData->mHairColor1.z + addoffset) / 200.0f);

			float ambient = engine::getInstance()->mRenderer->mScene->mAmbient;
			vec3 lightdir = engine::getInstance()->mRenderer->mScene->mLightDirection;
			if (app->mGameStatus != footballCraftApp::MenuStatus && pData->mHairType == 1)
			{
				glUniform3f(uHairColor1forExtraModel, (float)(pData->mHairColor1.x + addoffset) / 175.0f,(float)(pData->mHairColor1.y + addoffset) / 175.0f,(float)(pData->mHairColor1.z + addoffset) / 175.0f);

		
				//ambient = 0.75f;
				//lightdir.set(-lightdir.x, -lightdir.y, -lightdir.z);
				//lightdir.set(0.8, 0.5, 0);
			}
			mHairModels[pData->mHairType - 1]->setTransform(mPlayerModel->getTransform()* mat);
			mHairModels[pData->mHairType - 1]->render(cam, lightdir,  ambient, engine::getInstance()->mRenderer->mScene->mLightColor);

		}
	}

}

void playerGraphics::renderShadow(playerData* pData, int defIndex)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	mPlayerModel->setTransform(pData->mCurrentTransform);
	mPlayerModel->getMesh(0)->setActiveAnimationId(pData->mActiveAnimation);
	mPlayerModel->getMesh(0)->setAnimationTime(pData->mAnimationTime);
	mPlayerModel->getMesh(0)->setAnimationState(pData->mActiveAnimationState);

	animationSet *anset1 = mPlayerModel->getAnimation(pData->mActiveAnimation);
	anset1->computeActiveTransforms(pData->mAnimationTime);

	vec3 pos = mPlayerModel->getMesh(0)->getPositionOfVertex(mPosRefIndex);

	matrix matShdw; 
	matShdw.makeIdentity();
	matShdw.scale(4.0f);
	matShdw.m[12] = pos.x;
	matShdw.m[13] = 0.015f + (float)defIndex * 0.002f;
	matShdw.m[14] = pos.z;
	mShadowModel->setTransform(matShdw);

	if (app->mGameStatus != footballCraftApp::InitStatus && app->mGameStatus != footballCraftApp::MenuStatus && app->mGameStatus != footballCraftApp::LoadingStatus)
	{
		mShadowModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, engine::getInstance()->mRenderer->mScene->mLightColor);
	}

} 

void playerGraphics::load()
{

	mDefenderPhyModel = modelLoader::load("assets/models/playernohandphy.MSA");
	mDefenderPhyModel->mCullDisabled = true;

	mGoalKeeperPhyModel = modelLoader::load("assets/models/playerphy.MSA");
	mGoalKeeperPhyModel->mCullDisabled = true;

	mPlayerModel = modelLoader::load("assets/models/player.MSA");
	mPlayerModel->mCullDisabled = true;

	mPlayerModel->getMesh(0)->setTextureName(0, "assets/textures/template.png");
	mPlayerModel->getMesh(0)->setTextureName(1, "assets/textures/template.png");
	if (profileRepository::getDeviceQuality() == 0)
		mPlayerModel->getMesh(0)->setTextureName(2, "assets/textures/shirtadress.png");
	else
		mPlayerModel->getMesh(0)->setTextureName(2, "assets/textures/shirtadress_half.png");
	mPlayerModel->getMesh(0)->setTextureName(3, "assets/textures/template.png");
	mPlayerModel->getMesh(0)->setTextureName(4, "assets/textures/template.png");
	mPlayerModel->getMesh(0)->setTextureName(5, "assets/textures/template.png");
	mPlayerModel->getMesh(0)->setTextureName(6, "assets/textures/template.png");

	mPlayerModel->getMesh(0)->mTextureCount = 7;
	mPlayerModel->getMesh(0)->setProgramSource(shaders::mVertexShaderSoccerPlayer,shaders::mFragmentShaderSoccerPlayerDynamic,5);


	for (int i = 0; i < (int)NumberOfAnimationTypes; i++)
	{
		animationSet* animSet = modelLoader::loadAnimation(gAnimationFileNames[i].c_str());
		if (i == 0)
		{
			animSet->computeActiveTransforms(0.0f);
			animSet->calculateQuats();
		}
		if (i <= 2 || i == 12) // idle animations
			animSet->mLoopAnimation = true;

		mPlayerModel->addAnimation(animSet);

		mGoalKeeperPhyModel->addAnimation(animSet);
		mDefenderPhyModel->addAnimation(animSet);
	}

	engine::getInstance()->mRenderer->mScene->addModel(mPlayerModel);
	if (testphymodel)
	{
		engine::getInstance()->mRenderer->mScene->addModel(mGoalKeeperPhyModel);
		engine::getInstance()->mRenderer->mScene->addModel(mDefenderPhyModel);
	}

	//mHairVertedId = getVertexId(0.4531,0.5439,0.6992,0.7739);
	//mPosRefIndex = getVertexId(0.4785,0.5205,0.6005,0.6298);
	//mLeftHandVertedId= getVertexId(0.7714,0.8154,0.4248,0.4687);
	//mRightHandVertedId= getVertexId(0.1708,0.2197,0.4345,0.4687);

	mShadowModel = modelLoader::load("assets/models/shadow.MSA");
	mShadowModel->getMesh(0)->mTransparent = true;
	engine::getInstance()->mRenderer->mScene->addModel(mShadowModel);

	mHairModels[0] = modelLoader::load("assets/models/hair1.MSA");
	mHairModels[0]->getMesh(0)->setTextureName(1,"assets/textures/hair1normal.png");
	mHairModels[0]->getMesh(0)->mTwoSided = true;
	mHairModels[0]->getMesh(0)->mTransparent = true;
	mHairModels[0]->getMesh(0)->setProgramSource(shaders::mVertexShaderNormalMap,shaders::mFragmentShaderColoredNormalMap,4);
	engine::getInstance()->mRenderer->mScene->addModel(mHairModels[0]);

	mHairModels[1] = modelLoader::load("assets/models/hair2.MSA");
	mHairModels[1]->getMesh(0)->setTextureName(1,"assets/textures/hair2normal.png");
	mHairModels[1]->getMesh(0)->mTwoSided = true;
	mHairModels[1]->getMesh(0)->mTransparent = true;
	mHairModels[1]->getMesh(0)->setProgramSource(shaders::mVertexShaderNormalMap,shaders::mFragmentShaderColoredNormalMap,4);
	engine::getInstance()->mRenderer->mScene->addModel(mHairModels[1]);

	mHairModels[2] = modelLoader::load("assets/models/hair3.MSA");
	mHairModels[2]->getMesh(0)->setTextureName(1,"assets/textures/hair3normal.png");
	mHairModels[2]->getMesh(0)->mTwoSided = true;
	mHairModels[2]->getMesh(0)->mTransparent = true;
	mHairModels[2]->getMesh(0)->setProgramSource(shaders::mVertexShaderNormalMap,shaders::mFragmentShaderColoredNormalMap,4);
	engine::getInstance()->mRenderer->mScene->addModel(mHairModels[2]);

	mLeftGloveModel = modelLoader::load("assets/models/leftglove.MSA");
	engine::getInstance()->mRenderer->mScene->addModel(mLeftGloveModel);

	mRightGloveModel = modelLoader::load("assets/models/rightglove.MSA");
	engine::getInstance()->mRenderer->mScene->addModel(mRightGloveModel);

	mPlayerModel->setActiveAnimationId(PlayerIdle1);

	mDynamicTextureGoalKeeper = fileManager::loadTexture("assets/textures/gkshirtnum.png");
	mDynamicRivalTexture = fileManager::loadTexture("assets/textures/gkshirtnum.png");


}

int playerGraphics::getVertexId(float u1, float u2, float v1, float v2)
{
	// burasi--------------------------------
	mPlayerModel->getMesh(0)->setActiveAnimationId(0);
	mPlayerModel->getMesh(0)->setAnimationTime(0.0f);
	animationSet* anSetGk = mPlayerModel->getAnimation(mPlayerModel->getMesh(0)->getActiveAnimationId());
	if (anSetGk != NULL)
	{
		anSetGk->computeActiveTransforms(0.0f);
	}


	int index = -1;
	GLfloat* verts = mPlayerModel->getMesh(0)->mSkinnedVertices;

	for (int i = 0; i < mPlayerModel->getMesh(0)->getNumberOfVertices(); i ++)
	{

		vec3 pos = mPlayerModel->getMesh(0)->getPositionOfVertex(i);

		if (mPlayerModel->getMesh(0)->mSkinnedVertices[i * 16 + 6] > u1 && mPlayerModel->getMesh(0)->mSkinnedVertices[i * 16 + 6] < u2 &&
			mPlayerModel->getMesh(0)->mSkinnedVertices[i * 16 + 7] > v1 && mPlayerModel->getMesh(0)->mSkinnedVertices[i * 16 + 7] < v2)
		{
			index = i;
			break;
		}

	}
	//37128 -> 2.ci kemik


	return index;

	// burasi--------------------------------
}



void playerGraphics::createColorTextures(bool onlyPlayer)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	if (!onlyPlayer)
	{

		createColorTexture(app->mDefender);

	}

	

}

void playerGraphics::createColorTexture(playerData* pData)
{
	bitmapInterface* currentTexture;

	if (pData->mPlayerType == DefenderPlayer)
		currentTexture = defTexture;

	for (int x = 0; x < defTexture->width; x ++)
	{
		for (int y = 0; y < defTexture->height; y ++)
		{
			int detect1R, detect1G, detect1B, detect1A;
			int detect2R, detect2G, detect2B, detect2A;
			int typeR, typeG, typeB, typeA;
			int detailR, detailG, detailB, detailA;

			if (profileRepository::getDeviceQuality() == 0)
			{
				bitmapParts1->getPixelColor(x / 2, y/ 2, &detect1R, &detect1G, &detect1B, &detect1A);
				bitmapParts2->getPixelColor(x / 2, y/ 2, &detect2R, &detect2G, &detect2B, &detect2A);
				bitmapTypes->getPixelColor(x/ 2, y/ 2, &typeR, &typeG, &typeB, &typeA);
			}
			else
			{
				bitmapParts1->getPixelColor(x / 4, y / 4, &detect1R, &detect1G, &detect1B, &detect1A);
				bitmapParts2->getPixelColor(x / 4, y / 4, &detect2R, &detect2G, &detect2B, &detect2A);
				bitmapTypes->getPixelColor(x / 4, y / 4, &typeR, &typeG, &typeB, &typeA);
			}

			bitmapDetail->getPixelColor(x, y, &detailR, &detailG, &detailB, &detailA);

			float detailcolor = (float)detailR / 255.0f;
		
			float shirtfactor = (float)detect1R / 255.0f;
			float shortfactor = (float)detect1G / 255.0f;
			float sockfactor = (float)detect1B / 255.0f;
			float skinfactor = (float)detect2R / 255.0f;
			float hairfactor = (float)detect2G / 255.0f;
			float shoefactor = (float)detect2B / 255.0f;

			float skintypefactor = 1.0;
			if (pData->mSkinType == 0)
				skintypefactor = 1.3f;
			else if (pData->mSkinType == 1)
				skintypefactor = 1.15f;
			else if (pData->mSkinType == 3)
				skintypefactor = 0.8f;
			else if (pData->mSkinType == 4)
				skintypefactor = 0.6f;

			vec3 shoetypefactor;
			if (pData->mShoeType == 0)
				shoetypefactor.set(0.5, 0.5, 0.5);
			else if (pData->mShoeType == 1)
				shoetypefactor.set(0.14, 0.175, 0.9);
			else if (pData->mShoeType == 2)
				shoetypefactor.set(1.0, 0.175, 0.14);	
			else if (pData->mShoeType == 3)
				shoetypefactor.set(0.9, 0.9, 1.0);
			else if (pData->mShoeType == 4)
				shoetypefactor.set(1.1, 0.82, 0.25);

			//SHIRT
			if (pData->mShirtType == 0)
			{
				detailR = detailcolor * shirtfactor * (float)pData->mShirtColor1.x + (1.0 - shirtfactor) * detailR;
				detailG = detailcolor * shirtfactor * (float)pData->mShirtColor1.y + (1.0 - shirtfactor) * detailG;
				detailB = detailcolor * shirtfactor * (float)pData->mShirtColor1.z + (1.0 - shirtfactor) * detailB;
			}
			else if (pData->mShirtType == 1)
			{
				detailR = detailcolor * shirtfactor * (((float)typeR/ 255.0f)  * ((float)pData->mShirtColor1.x) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mShirtColor2.x)) + (1.0 - shirtfactor) * detailR;
				detailG = detailcolor * shirtfactor * (((float)typeR/ 255.0f)  * ((float)pData->mShirtColor1.y) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mShirtColor2.y)) + (1.0 - shirtfactor) * detailG;
				detailB = detailcolor * shirtfactor * (((float)typeR/ 255.0f)  * ((float)pData->mShirtColor1.z) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mShirtColor2.z)) + (1.0 - shirtfactor) * detailB;
			}
			else if (pData->mShirtType == 2)
			{
				detailR = detailcolor * shirtfactor * (((float)typeG/ 255.0f)  * ((float)pData->mShirtColor1.x) + (1.0 - ((float)typeG/ 255.0f))  * ((float)pData->mShirtColor2.x)) + (1.0 - shirtfactor) * detailR;
				detailG = detailcolor * shirtfactor * (((float)typeG/ 255.0f)  * ((float)pData->mShirtColor1.y) + (1.0 - ((float)typeG/ 255.0f))  * ((float)pData->mShirtColor2.y)) + (1.0 - shirtfactor) * detailG;
				detailB = detailcolor * shirtfactor * (((float)typeG/ 255.0f)  * ((float)pData->mShirtColor1.z) + (1.0 - ((float)typeG/ 255.0f))  * ((float)pData->mShirtColor2.z)) + (1.0 - shirtfactor) * detailB;
			}
			else if (pData->mShirtType == 3)
			{
				detailR = detailcolor * shirtfactor * (((float)typeB/ 255.0f)  * ((float)pData->mShirtColor1.x) + (1.0 - ((float)typeB/ 255.0f))  * ((float)pData->mShirtColor2.x)) + (1.0 - shirtfactor) * detailR;
				detailG = detailcolor * shirtfactor * (((float)typeB/ 255.0f)  * ((float)pData->mShirtColor1.y) + (1.0 - ((float)typeB/ 255.0f))  * ((float)pData->mShirtColor2.y)) + (1.0 - shirtfactor) * detailG;
				detailB = detailcolor * shirtfactor * (((float)typeB/ 255.0f)  * ((float)pData->mShirtColor1.z) + (1.0 - ((float)typeB/ 255.0f))  * ((float)pData->mShirtColor2.z)) + (1.0 - shirtfactor) * detailB;
			}
			else if (pData->mShirtType == 4)
			{
				int tempdetfactor = detailG;

				detailR = detailcolor * shirtfactor * (((float)tempdetfactor/ 255.0f)  * ((float)pData->mShirtColor1.x) + (1.0 - ((float)tempdetfactor/ 255.0f))  * ((float)pData->mShirtColor2.x)) + (1.0 - shirtfactor) * detailR;
				detailG = detailcolor * shirtfactor * (((float)tempdetfactor/ 255.0f)  * ((float)pData->mShirtColor1.y) + (1.0 - ((float)tempdetfactor/ 255.0f))  * ((float)pData->mShirtColor2.y)) + (1.0 - shirtfactor) * detailG;
				detailB = detailcolor * shirtfactor * (((float)tempdetfactor/ 255.0f)  * ((float)pData->mShirtColor1.z) + (1.0 - ((float)tempdetfactor/ 255.0f))  * ((float)pData->mShirtColor2.z)) + (1.0 - shirtfactor) * detailB;


			}
			else if (pData->mShirtType == 5)
			{
				int tempdetfactor = detailB;

				detailR = detailcolor * shirtfactor * (((float)tempdetfactor/ 255.0f)  * ((float)pData->mShirtColor1.x) + (1.0 - ((float)tempdetfactor/ 255.0f))  * ((float)pData->mShirtColor2.x)) + (1.0 - shirtfactor) * detailR;
				detailG = detailcolor * shirtfactor * (((float)tempdetfactor/ 255.0f)  * ((float)pData->mShirtColor1.y) + (1.0 - ((float)tempdetfactor/ 255.0f))  * ((float)pData->mShirtColor2.y)) + (1.0 - shirtfactor) * detailG;
				detailB = detailcolor * shirtfactor * (((float)tempdetfactor/ 255.0f)  * ((float)pData->mShirtColor1.z) + (1.0 - ((float)tempdetfactor/ 255.0f))  * ((float)pData->mShirtColor2.z)) + (1.0 - shirtfactor) * detailB;
			}

			//SHORT
			if (pData->mShortType == 0)
			{
				detailR = detailcolor * shortfactor * (float)pData->mShortColor1.x + (1.0 - shortfactor) * detailR;
				detailG = detailcolor * shortfactor * (float)pData->mShortColor1.y + (1.0 - shortfactor) * detailG;
				detailB = detailcolor * shortfactor * (float)pData->mShortColor1.z + (1.0 - shortfactor) * detailB;
			}
			else if (pData->mShortType == 1)
			{
				detailR = detailcolor * shortfactor * (((float)typeR/ 255.0f)  * ((float)pData->mShortColor1.x) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mShortColor2.x)) + (1.0 - shortfactor) * detailR;
				detailG = detailcolor * shortfactor * (((float)typeR/ 255.0f)  * ((float)pData->mShortColor1.y) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mShortColor2.y)) + (1.0 - shortfactor) * detailG;
				detailB = detailcolor * shortfactor * (((float)typeR/ 255.0f)  * ((float)pData->mShortColor1.z) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mShortColor2.z)) + (1.0 - shortfactor) * detailB;
			}
			else if (pData->mShortType == 2)
			{
				detailR = detailcolor * shortfactor * (((float)typeG/ 255.0f)  * ((float)pData->mShortColor1.x) + (1.0 - ((float)typeG/ 255.0f))  * ((float)pData->mShortColor2.x)) + (1.0 - shortfactor) * detailR;
				detailG = detailcolor * shortfactor * (((float)typeG/ 255.0f)  * ((float)pData->mShortColor1.y) + (1.0 - ((float)typeG/ 255.0f))  * ((float)pData->mShortColor2.y)) + (1.0 - shortfactor) * detailG;
				detailB = detailcolor * shortfactor * (((float)typeG/ 255.0f)  * ((float)pData->mShortColor1.z) + (1.0 - ((float)typeG/ 255.0f))  * ((float)pData->mShortColor2.z)) + (1.0 - shortfactor) * detailB;
			}
			else if (pData->mShortType == 3)
			{
				detailR = detailcolor * shortfactor * (((float)typeB/ 255.0f)  * ((float)pData->mShortColor1.x) + (1.0 - ((float)typeB/ 255.0f))  * ((float)pData->mShortColor2.x)) + (1.0 - shortfactor) * detailR;
				detailG = detailcolor * shortfactor * (((float)typeB/ 255.0f)  * ((float)pData->mShortColor1.y) + (1.0 - ((float)typeB/ 255.0f))  * ((float)pData->mShortColor2.y)) + (1.0 - shortfactor) * detailG;
				detailB = detailcolor * shortfactor * (((float)typeB/ 255.0f)  * ((float)pData->mShortColor1.z) + (1.0 - ((float)typeB/ 255.0f))  * ((float)pData->mShortColor2.z)) + (1.0 - shortfactor) * detailB;
			}

			//SOCK
			if (pData->mSockType == 0)
			{
				detailR = detailcolor * sockfactor * (float)pData->mSockColor1.x + (1.0 - sockfactor) * detailR;
				detailG = detailcolor * sockfactor * (float)pData->mSockColor1.y + (1.0 - sockfactor) * detailG;
				detailB = detailcolor * sockfactor * (float)pData->mSockColor1.z + (1.0 - sockfactor) * detailB;
			}
			else if (pData->mSockType == 1)
			{
				detailR = detailcolor * sockfactor * (((float)typeR/ 255.0f)  * ((float)pData->mSockColor1.x) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mSockColor2.x)) + (1.0 - sockfactor) * detailR;
				detailG = detailcolor * sockfactor * (((float)typeR/ 255.0f)  * ((float)pData->mSockColor1.y) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mSockColor2.y)) + (1.0 - sockfactor) * detailG;
				detailB = detailcolor * sockfactor * (((float)typeR/ 255.0f)  * ((float)pData->mSockColor1.z) + (1.0 - ((float)typeR/ 255.0f))  * ((float)pData->mSockColor2.z)) + (1.0 - sockfactor) * detailB;
			}
			//SKIN
			if (pData->mPlayerType != DefenderPlayer && pData->mPlayerType != GoalKeeper )
			{
				detailR = skinfactor * skintypefactor * (float)detailR + (1.0 - skinfactor) * detailR;
				detailG = skinfactor * skintypefactor * (float)detailG + (1.0 - skinfactor) * detailG;
				detailB = skinfactor * skintypefactor * (float)detailB + (1.0 - skinfactor) * detailB;
			}
			//SHOES
			{
				detailR = shoefactor * shoetypefactor.x * ((float)detailR + shoetypefactor.x * 60.0f)+ (1.0 - shoefactor) * detailR;
				detailG = shoefactor * shoetypefactor.y * ((float)detailG + shoetypefactor.y * 60.0f)+ (1.0 - shoefactor) * detailG;
				detailB = shoefactor * shoetypefactor.z * ((float)detailB + shoetypefactor.z * 60.0f)+ (1.0 - shoefactor) * detailB;
			}

			float hairtypefactor = 1.0f;

			float addoffset = 40;
			if (pData->mHairType == 3 || pData->mHairType == 0)
				addoffset = 20;

			if (pData->mHairType == 1)
			{
				addoffset = 0.0f;
				hairtypefactor = 300.0f / 255.0f;
			}
			else
				hairtypefactor = 200.0f / 255.0f;

			//HAIR
			if (pData->mPlayerType != DefenderPlayer && pData->mPlayerType != GoalKeeper)
			{
				detailR = detailcolor * hairfactor * (((float)pData->mHairColor1.x + addoffset) / hairtypefactor) + (1.0 - hairfactor) * detailR;
				detailG = detailcolor * hairfactor * (((float)pData->mHairColor1.y + addoffset) / hairtypefactor) + (1.0 - hairfactor) * detailG;
				detailB = detailcolor * hairfactor * (((float)pData->mHairColor1.z + addoffset) / hairtypefactor) + (1.0 - hairfactor) * detailB;
			}


			if (detailR > 255)
				detailR = 255;
			if (detailG > 255)
				detailG = 255;
			if (detailB > 255)
				detailB = 255;

			int spec = detect2R * detailcolor + detect2B * detailcolor + detect1R * detailcolor * 0.5 + detect1G * detailcolor * 0.15; // skin + shoes


			currentTexture->setPixelColor(x, y, detailR, detailG, detailB, spec);
		}
	}	
	currentTexture->reloadGPUTexture();
}

void playerGraphics::restoreGPUDatas()
{
	std::string sp1 = shaderDB::getPostEffectedSource(shaders::mFragmentShaderSoccerPlayerDynamic);
	std::string sp2 = shaderDB::getPostEffectedSource(shaders::mFragmentShaderSoccerPlayerTextDynamic);
	std::string sp3 = shaderDB::getPostEffectedSource(shaders::mFragmentShaderSoccerPlayerStatic);
	std::string sp4 = shaderDB::getPostEffectedSource(shaders::mFragmentShaderSoccerPlayerDefenderStatic);

	mDynamicProgram = shaderDB::createProgram(shaders::mVertexShaderSoccerPlayer,sp1.c_str(),5);
	mTextDynamicProgram = shaderDB::createProgram(shaders::mVertexShaderSoccerPlayer,sp2.c_str(),5);
	mStaticProgram = shaderDB::createProgram(shaders::mVertexShaderSoccerPlayer,sp3.c_str(),5);
	mDefenderStaticProgram = shaderDB::createProgram(shaders::mVertexShaderSoccerPlayer,sp4.c_str(),5);

	uShortColor1 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShortColor1");
	uShortColor2 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShortColor2");
	uShirtColor1 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShirtColor1");
	uShirtColor2 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShirtColor2");
	uShirtColor3 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShirtColor3");
	uSockColor1 = glGetUniformLocation(mDynamicProgram->mProgramId, "uSockColor1");
	uSockColor2 = glGetUniformLocation(mDynamicProgram->mProgramId, "uSockColor2");
	uHairColor1 = glGetUniformLocation(mDynamicProgram->mProgramId, "uHairColor1");
	uSkinColor1 = glGetUniformLocation(mDynamicProgram->mProgramId, "uSkinColor1");
	uShoeColor1 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShoeColor1");
	uShortType1 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShortType1");
	uShirtType1 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShirtType1");
	uShirtType2 = glGetUniformLocation(mDynamicProgram->mProgramId, "uShirtType2");
	uEyePos = glGetUniformLocation(mDynamicProgram->mProgramId, "uEyePos");

	uHairColor1forExtraModel = glGetUniformLocation(mHairModels[2]->getMesh(0)->mProgram, "uColor");
	uHairEyePos = glGetUniformLocation(mHairModels[2]->getMesh(0)->mProgram, "uEyePos");

	uShirtColorEx = glGetUniformLocation(mTextDynamicProgram->mProgramId, "uShirtColor3");
	uEyePosEx = glGetUniformLocation(mTextDynamicProgram->mProgramId, "uEyePos");

	uEyePosEx2 = glGetUniformLocation(mStaticProgram->mProgramId, "uEyePos");

	uEyePosEx3 = glGetUniformLocation(mDefenderStaticProgram->mProgramId, "uEyePos");
	uHairColorEx3 = glGetUniformLocation(mDefenderStaticProgram->mProgramId, "uHairColor1");
	uSkinColorEx3 = glGetUniformLocation(mDefenderStaticProgram->mProgramId, "uSkinColor1");

	bitmapTypes->reloadGPUTexture();
	bitmapParts1->reloadGPUTexture();
	bitmapParts2->reloadGPUTexture();
	bitmapDetail->reloadGPUTexture();
	bitmapSpecular->reloadGPUTexture();

	if (defTexture != NULL)
	{		
		defTexture->reloadGPUTexture();		
	}

	mDynamicTexture = mPlayerModel->getMesh(0)->getTexture(1);

	mDynamicTextureGoalKeeper = fileManager::loadTexture("assets/textures/gkshirtnum.png");
	if (mDynamicRivalTexture == NULL)
		mDynamicRivalTexture = fileManager::loadTexture("assets/textures/gkshirtnum.png");

}
