
#include "soccerField.h"
#include <sstream>
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"
#include "../msA/Graphics/shaderDB.h"
#include "../msA/util/mathUtil.h"
#include "../msA/util/profileRepository.h"



int timerss = 0;



soccerField::soccerField()
{
	mSoccerFieldLenght = 107.4f;
	mSoccerFieldWidth = 71.0f;

	mSoccerGoalHeight = 2.36f;
	mSoccerGoalWidth = 7.04f;

	mGoalDirekRadius = 0.07f;

	mPenaltyLine = 37.0f;

	mIntensityTimer = 0.0f;
}

void soccerField::update()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	if (app->mUsePhoto)
	{
		mIntensityTimer += renderer::getInstance()->mDeltaTime;

		if (mIntensityTimer > 3.0)
		{
			int iins = mIntensityTimer / 3.0f;
			mIntensityTimer = mIntensityTimer - (float)iins * 3.0f;
		}


		for (int i = 0; i < PHOTO_FLASH_COUNT; i++)
		{
			mIntensityValues[i] = 0.0f;

			float ktime = mIntensityTimer -  (mIntensityStartValues[i] * 2.5);
			
			if (ktime >= 0.0 && ktime <= 0.6)
			{
				mIntensityValues[i] = mathUtil::abs(ktime - 0.3);
				mIntensityValues[i] = 0.3 - mIntensityValues[i];
				mIntensityValues[i] *= 6.66f;
			}

		}
	
	}

}

void soccerField::postRender()
{
	matrix matFront;
	matFront.makeIdentity();
	matrix matBack;
	matBack.rotateY(mathUtil::degreesToRadians(180.0f));



	mSoccerGoalModel->setTransform(matFront);
	mSoccerGoalModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);


	int index = mNetAnimationTime * 30.0f;
	if (index >= SOCCER_NET_MODEL_COUNT)
		index = SOCCER_NET_MODEL_COUNT - 1;

	mSoccerNetModels[index]->setTransform(matFront);
	mSoccerNetModels[index]->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

	mSoccerGoalModel->setTransform(matBack);
	mSoccerGoalModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);


	mSoccerNetModels[0]->setTransform(matBack);
	mSoccerNetModels[0]->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

}

void soccerField::render()
{
	mSoccerFieldModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

	mSoccerFrontStadiumModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

	mSoccerBackStadiumModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

    mSoccerFrontAdvertisementModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);
    
    mSoccerBackAdvertisementModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);
    
    // todo device for ip4 s
    if (profileRepository::getDeviceQuality() == 0)
    {
        mFrontFlagModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

        mFrontFlagDepModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

        mBackFlagModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

        mBackFlagDepModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);


        mSoccerFrontCatiModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

        mSoccerBackCatiModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

        mSoccerFrontSupporterModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

        mSoccerBackSupporterModel->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

    }
	if (profileRepository::getDeviceQuality() == 0)
	{

		mL1Model->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

		mL2Model->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

		mL3Model->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

	
	
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
		if (app->mUsePhoto)
		{
			if (app->mGameStatus != footballCraftApp::ShotDecideStatus)
			for (int i = 0; i < PHOTO_FLASH_COUNT; i++)
			{
				mSoccerSupporterFlashModel->getMesh(i)->activateProgram();

				glUniform1f(uIntensity, mIntensityValues[i]);

				mSoccerSupporterFlashModel->getMesh(i)->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

			}
		}

	}
	
}

void soccerField::load()
{
	mSoccerFieldModel = modelLoader::load("assets/models/field.MSA");
	for (int i = 0; i < mSoccerFieldModel->getNumberOfMeshes() ;i ++)
	{
		mSoccerFieldModel->getMesh(i)->mTextureCount = 2;
		mSoccerFieldModel->getMesh(i)->setTextureName(1, "assets/textures/grassdisplace.jpg");
		mSoccerFieldModel->getMesh(i)->setProgramSource(shaders::mVertexShaderDetailMap,shaderDB::getPostEffectedSource(shaders::mFragmentShaderDetailMap),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mSoccerFieldModel);

	mSoccerFieldModel->mCullDisabled = true;

	
	mSoccerGoalModel = modelLoader::load("assets/models/soccergoalINDEXED.MSA");
	mSoccerGoalModel->setLightingEnable(false);	
	for (int i = 0; i < mSoccerGoalModel->getNumberOfMeshes() ;i ++)
	{
		mSoccerGoalModel->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderNoLight),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mSoccerGoalModel);

	for (int i = 0; i < SOCCER_NET_MODEL_COUNT; i++)
	{
		std::stringstream ss;
		ss << "assets/models/soccernet/soccernet_";
		ss << i;
		ss << ".MSA";
		mSoccerNetModels[i] = modelLoader::load(ss.str().c_str());
		mSoccerNetModels[i]->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderNets),3);
		engine::getInstance()->mRenderer->mScene->addModel(mSoccerNetModels[i]);
	}



	mSoccerFrontStadiumModel = modelLoader::load("assets/models/frontstadConnectedINDEXED.MSA");
	for (int i = 0; i < mSoccerFrontStadiumModel->getNumberOfMeshes() ;i ++)
	{
		if (mSoccerFrontStadiumModel->getMesh(i)->getTextureName(0).compare("assets/textures/rail2.bmp") != 0)
			mSoccerFrontStadiumModel->getMesh(i)->setProgramSource(shaders::mVertexShaderStad,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderStad),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mSoccerFrontStadiumModel);    

	mSoccerBackStadiumModel = modelLoader::load("assets/models/backstadConnectedINDEXED.MSA");
	for (int i = 0; i < mSoccerBackStadiumModel->getNumberOfMeshes() ;i ++)
	{
		if (mSoccerBackStadiumModel->getMesh(i)->getTextureName(0).compare("assets/textures/rail2.bmp") != 0)
			mSoccerBackStadiumModel->getMesh(i)->setProgramSource(shaders::mVertexShaderStad,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderStad),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mSoccerBackStadiumModel);    


	mSoccerFrontSupporterModel = modelLoader::load("assets/models/frontsupConnectedINDEXED.MSA");
	for (int i = 0; i < mSoccerFrontSupporterModel->getNumberOfMeshes() ;i ++)
	{
		mSoccerFrontSupporterModel->getMesh(i)->setProgramSource(shaders::mVertexShaderStad,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderStad),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mSoccerFrontSupporterModel);
	mSoccerFrontSupporterModel->getMesh(0)->mTransparent = true;

	////////////////////////////////////////////////////////////////////
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	if (app->mUsePhoto)
	{
		bool applied = true;
		if (applied)
		{
			mSoccerSupporterFlashModel = modelLoader::load("assets/models/flash.MSA");	

			for (int i = 0; i < PHOTO_FLASH_COUNT; i++)
			{				
				
				mIntensityStartValues[i] = ((float)i / (float)PHOTO_FLASH_COUNT);
			
			}
		}
		else
		{

			std::vector<vec3> positions;

			vec2 refPoints[5];
			refPoints[0] = vec2(6.415f - 0.5f, 79.01f + 0.85f);
			refPoints[1] = vec2(7.465f - 0.5f, 81.036 - 1.0f);
			refPoints[2] = vec2(8.55f - 0.5f, 83.059f - 1.0f);
			refPoints[3] = vec2(9.583f - 0.5f, 85.027f - 1.0f);
			refPoints[4] = vec2(10.648f - 0.5f, 87.053f - 1.0f);

			vec2 setPoints[5];
			setPoints[0] = vec2(-6.3 +1.5, 5.79-1.5);
			setPoints[1] = vec2(7.17+1.5, 19.31-1.5);
			setPoints[2] = vec2(20.67+1.5, 32.85-1.5);
			setPoints[3] = vec2(-7.68-1.5, -19.83+1.5);
			setPoints[4] = vec2(-21.19-1.5, -33.33+1.5);

			for (int i = 0; i < PHOTO_FLASH_COUNT; i++)
			{
				int r1 = i % 5;
				int r2 = rand() % 4;
				float r3 = rand() % 10000;
				float r4 = rand() % 100 - 50;

				r4 /= 1000.0f;
				
				r3 *= ((setPoints[r1].y - setPoints[r1].x) / 10000.0f);
				r3 += setPoints[r1].x;

				positions.push_back(vec3(r3, refPoints[r2].x + r4, refPoints[r2].y));

				mIntensityStartValues[i] = ((float)i / (float)PHOTO_FLASH_COUNT);
			
			}
			
		
			mSoccerSupporterFlashModel = new model;


			for (int i = 0; i < positions.size(); i++)
			{
				vec3 pos = positions[i];
				mesh* meshtoadd = new mesh;

				float len = 0.2f;
				float depth = 0.0f;
				GLfloat* vertices = new GLfloat[8 * 6];

				vertices[0] = len + pos.x;
				vertices[1] = -len + pos.y;
				vertices[2] = depth + pos.z;

				vertices[6] = 1;
				vertices[7] = 0;

				vertices[8] = -len + pos.x;
				vertices[9] = -len + pos.y;
				vertices[10] = depth + pos.z;

				vertices[14] = 0;
				vertices[15] = 0;

				vertices[16] = len + pos.x;
				vertices[17] = len + pos.y;
				vertices[18] = depth + pos.z;

				vertices[22] = 1;
				vertices[23] = 1;

				vertices[24] = len + pos.x;
				vertices[25] = len + pos.y;
				vertices[26] = depth + pos.z;

				vertices[30] = 1;
				vertices[31] = 1;

				vertices[32] = -len + pos.x;
				vertices[33] = -len + pos.y;
				vertices[34] = depth + pos.z;

				vertices[38] = 0;
				vertices[39] = 0;

				vertices[40] = -len + pos.x;
				vertices[41] = len + pos.y;
				vertices[42] = depth + pos.z;

				vertices[46] = 0;
				vertices[47] = 1;

				meshtoadd->mVertices = vertices;
				matrix mat;
				mat.makeIdentity();
				meshtoadd->setTransform(mat);
				meshtoadd->setNumberOfVertices(6);
				meshtoadd->mIndexed = false;
				meshtoadd->mTwoSided = true;
				meshtoadd->mTransparent = true;
				meshtoadd->mBlendType = 1;
				meshtoadd->mLightingEnable = false;
				meshtoadd->setTextureName(0, "assets/textures/gl.png");
				meshtoadd->mBoundingBox.mPosition = pos;
				meshtoadd->mBoundingBox.mWidth = meshtoadd->mBoundingBox.mHeight = meshtoadd->mBoundingBox.mLength = len;
				mSoccerSupporterFlashModel->addMesh(meshtoadd);
			

			}
			modelLoader::save(mSoccerSupporterFlashModel, "assets/models/flash.MSA");
		}
		

		for (int i = 0; i < mSoccerSupporterFlashModel->getNumberOfMeshes() ;i ++)
		mSoccerSupporterFlashModel->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderGlowPhoto),3);

		engine::getInstance()->mRenderer->mScene->addModel(mSoccerSupporterFlashModel);
		uIntensity = glGetUniformLocation(mSoccerSupporterFlashModel->getMesh(0)->getProgram(), "uIntensity");
	}
	/////////////////////////////////////////////////////////////////////

	mSoccerBackSupporterModel = modelLoader::load("assets/models/backsupConnectedINDEXED.MSA");
	for (int i = 0; i < mSoccerBackSupporterModel->getNumberOfMeshes() ;i ++)
	{
		mSoccerBackSupporterModel->getMesh(i)->setProgramSource(shaders::mVertexShaderStad,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderStad),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mSoccerBackSupporterModel);
	mSoccerBackSupporterModel->getMesh(0)->mTransparent = true;


	mSoccerFrontCatiModel = modelLoader::load("assets/models/frontcati.MSA");
	for (int i = 0; i < mSoccerFrontCatiModel->getNumberOfMeshes() ;i ++)
	{
		mSoccerFrontCatiModel->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShader),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mSoccerFrontCatiModel);
	mSoccerFrontCatiModel->getMesh(0)->mTransparent = true;

	
	mSoccerBackCatiModel = modelLoader::load("assets/models/backcati.MSA");
	for (int i = 0; i < mSoccerBackCatiModel->getNumberOfMeshes() ;i ++)
	{
		mSoccerBackCatiModel->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShader),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mSoccerBackCatiModel);
	mSoccerBackCatiModel->getMesh(0)->mTransparent = true;

	mSoccerFrontAdvertisementModel = modelLoader::load("assets/models/frontadver.MSA");
	for (int i = 0; i < mSoccerFrontAdvertisementModel->getNumberOfMeshes(); i ++)
		mSoccerFrontAdvertisementModel->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderAdverPanel),3);

	engine::getInstance()->mRenderer->mScene->addModel(mSoccerFrontAdvertisementModel);


	mSoccerBackAdvertisementModel = modelLoader::load("assets/models/backadver.MSA");
	for (int i = 0; i < mSoccerBackAdvertisementModel->getNumberOfMeshes(); i ++)
		mSoccerBackAdvertisementModel->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderAdverPanel),3);

	engine::getInstance()->mRenderer->mScene->addModel(mSoccerBackAdvertisementModel);



	mFrontFlagModel = modelLoader::load("assets/models/frontflagConnected.MSA");
	for (int i = 0; i < mFrontFlagModel->getNumberOfMeshes() ;i ++)
	{
		mFrontFlagModel->getMesh(i)->setProgramSource(shaders::mVertexShaderStad,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderStad),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mFrontFlagModel);


	mFrontFlagDepModel = modelLoader::load("assets/models/frontflagDepConnected.MSA");
	for (int i = 0; i < mFrontFlagDepModel->getNumberOfMeshes() ;i ++)
	{
		mFrontFlagDepModel->getMesh(i)->setProgramSource(shaders::mVertexShaderStad,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderStad),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mFrontFlagDepModel);


	mBackFlagModel = modelLoader::load("assets/models/backflagConnected.MSA");
	for (int i = 0; i < mBackFlagModel->getNumberOfMeshes() ;i ++)
	{
		mBackFlagModel->getMesh(i)->setProgramSource(shaders::mVertexShaderStad,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderStad),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mBackFlagModel);


	mBackFlagDepModel = modelLoader::load("assets/models/backflagDepConnected.MSA");
	for (int i = 0; i < mBackFlagDepModel->getNumberOfMeshes() ;i ++)
	{
		mBackFlagDepModel->getMesh(i)->setProgramSource(shaders::mVertexShaderStad,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderStad),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mBackFlagDepModel);





	mL1Model = modelLoader::load("assets/models/lamps.MSA");
	for (int i = 0; i < mL1Model->getNumberOfMeshes() ;i ++)
	{
		mL1Model->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShader),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mL1Model);



	mL2Model = modelLoader::load("assets/models/lampdirek.MSA");
	for (int i = 0; i < mL2Model->getNumberOfMeshes() ;i ++)
	{
		mL2Model->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShader),3);	
	}
	engine::getInstance()->mRenderer->mScene->addModel(mL2Model);
	mL2Model->getMesh(0)->mTransparent = true;


	mL3Model = modelLoader::load("assets/models/glow.MSA");
	mL3Model->getMesh(0)->mTransparent = true;
	mL3Model->getMesh(0)->mBlendType = 1;
	mL3Model->getMesh(0)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource2(shaders::mFragmentShaderGlow),3);

	engine::getInstance()->mRenderer->mScene->addModel(mL3Model);




}
