
#include "gui.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Graphics/shaderDB.h"
#include "../msA/Util/profileRepository.h"

#include <sstream>
#include "footballCraftApp.h"


//----------------------------------------------------------------------

gui::gui()
{
	mNormalFont = new font();
	mSmallFont = new font();
	//mBigFont = new font();
	mBiggerFont = new font();
	
	mWidth = mHeight = 0;

	mEnabled = true;

	mCurrentMenu = NULL;

	mChoosenFontSize = mSmallFontSize = /*mBigFontSize =*/ mBiggerFontSize = 0;
	
	bitmapPictureParts = new bitmapInterface;
	bitmapPicture = new bitmapInterface;

	bitmapPictureParts->load("assets/textures/teaminfo.png");

	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i] = NULL;
	}
}


void gui::onSurfaceCreated()
{
	mSurfaceCreated = true;



	LOGE("Gui Surface Created");
	if (mChoosenFontSize != 0)
	{
		mNormalFont->load("assets/fonts/arialbd.ttf", mChoosenFontSize);		
	}
	if (mSmallFontSize != 0)
	{
		mSmallFont->load("assets/fonts/arialbd.ttf", mSmallFontSize);		
	}
/*	if (mBigFontSize != 0)
	{
		mBigFont->load("assets/fonts/arialbd.ttf", mBigFontSize);		
	}*/
	if (mBiggerFontSize != 0)
	{
		mBiggerFont->load("assets/fonts/arialbd.ttf", mBiggerFontSize);		
	}


}

void gui::load()
{
	
	mMenuModelTavan = modelLoader::load("assets/models/menumodeltavan.MSA");
	for (int i = 0; i < mMenuModelTavan->getNumberOfMeshes() ;i ++)
	{
		mMenuModelTavan->getMesh(i)->setProgramSource(shaders::mVertexShaderMenuPropModern,shaderDB::getPostEffectedSource(shaders::mFragmentShaderMenuPropModern),3);
	}
	engine::getInstance()->mRenderer->mScene->addModel(mMenuModelTavan);

	mMenuModelPicture = modelLoader::load("assets/models/menumodelpicture.MSA");
	for (int i = 0; i < mMenuModelPicture->getNumberOfMeshes() ;i ++)
	{
		mMenuModelPicture->getMesh(i)->setProgramSource(shaders::mVertexShaderMenuPropModern,shaderDB::getPostEffectedSource(shaders::mFragmentShaderMenuPropModern),3);
	}
	engine::getInstance()->mRenderer->mScene->addModel(mMenuModelPicture);

	mMenuModelFloor = modelLoader::load("assets/models/menumodelfloor.MSA");
	for (int i = 0; i < mMenuModelFloor->getNumberOfMeshes(); i++)
	{
		if (profileRepository::getDeviceQuality() == 0) // best quality
		{
			mMenuModelFloor->getMesh(i)->mTextureCount = 5;
			mMenuModelFloor->getMesh(i)->mTextureOverrided[1] = true;
			mMenuModelFloor->getMesh(i)->setProgramSource(shaders::mVertexShaderStaticAndDynamicReceiveShadow,shaderDB::getPostEffectedSource(shaders::mFragmentShaderStaticAndDynamicReceiveShadow),3);	
			mMenuModelFloor->getMesh(i)->mReceiveShadow = true;		
			mMenuModelFloor->getMesh(i)->setTextureName(2, "assets/textures/menushadows.jpg", false);
			mMenuModelFloor->getMesh(i)->setTextureName(3, "assets/textures/floornormal.jpg");
			mMenuModelFloor->getMesh(i)->setTextureName(4, "assets/textures/floorspec.jpg");
		}
		else
		{
			mMenuModelFloor->getMesh(i)->mTextureCount = 4;
			mMenuModelFloor->getMesh(i)->setProgramSource(shaders::mVertexShaderStaticReceiveShadow,shaderDB::getPostEffectedSource(shaders::mFragmentShaderStaticReceiveShadow),3);		
			mMenuModelFloor->getMesh(i)->setTextureName(1, "assets/textures/menushadows.jpg", false);
			mMenuModelFloor->getMesh(i)->setTextureName(2, "assets/textures/floornormal.jpg");
			mMenuModelFloor->getMesh(i)->setTextureName(3, "assets/textures/floorspec.jpg");
		}


	}
	engine::getInstance()->mRenderer->mScene->addModel(mMenuModelFloor);

	mMenuModelWalls = modelLoader::load("assets/models/menumodelwalls.MSA");
	for (int i = 0; i < mMenuModelWalls->getNumberOfMeshes(); i++)
	{
		mMenuModelWalls->getMesh(i)->mTextureCount = 3;		
		mMenuModelWalls->getMesh(i)->setProgramSource(shaders::mVertexShaderDoubleLightReceiveShadow, shaderDB::getPostEffectedSource(shaders::mFragmentShaderDoubleLightReceiveShadow),4);	
		mMenuModelWalls->getMesh(i)->mReceiveShadow = true;	
		mMenuModelWalls->getMesh(i)->setTextureName(1, "assets/textures/wallnormalmap.bmp");
		mMenuModelWalls->getMesh(i)->setTextureName(2, "assets/textures/menushadows.jpg", false);
	}
	engine::getInstance()->mRenderer->mScene->addModel(mMenuModelWalls);

	mMenuModelStaffs = modelLoader::load("assets/models/menumodelstaff.MSA");
	for (int i = 0; i < mMenuModelStaffs->getNumberOfMeshes(); i++)
	{
		mMenuModelStaffs->getMesh(i)->setProgramSource(shaders::mVertexShaderMenuPropModern, shaderDB::getPostEffectedSource(shaders::mFragmentShaderMenuPropModernDoubleLight),3);
	}
	
	engine::getInstance()->mRenderer->mScene->addModel(mMenuModelStaffs);

	mMenuModelPrestige = modelLoader::load("assets/models/menumodelprestige.MSA");
	for (int i = 0; i < mMenuModelPrestige->getNumberOfMeshes(); i++)
	{
		mMenuModelPrestige->getMesh(i)->mLightingEnable = false;		
		mMenuModelPrestige->getMesh(i)->setProgramSource(shaders::mVertexShader,shaderDB::getPostEffectedSource(shaders::mFragmentShaderNoLight),3);	

	}
	engine::getInstance()->mRenderer->mScene->addModel(mMenuModelPrestige);
	
	
	mMenuModelClock = modelLoader::load("assets/models/menumodelclock.MSA");
	for (int i = 0; i < mMenuModelClock->getNumberOfMeshes(); i++)
	{
		if (mMenuModelClock->getMesh(i)->mName.compare("saniye") == 0)
		{
			//----------------------------------------------------
			mSecondMesh = mMenuModelClock->getMesh(i);
			mSecondMat = mSecondMesh->getTransform();
			mSecondMesh->applytransformToVertices();

			matrix mat;
			mat.makeIdentity();
			mat.m[12] = -mSecondMat.m[12];
			mat.m[13] = -mSecondMat.m[13];
			mat.m[14] = -mSecondMat.m[14];
			mSecondMesh->setTransform(mat);

			mSecondMesh->applytransformToVertices();

			mat.m[12] = mSecondMat.m[12];
			mat.m[13] = mSecondMat.m[13];
			mat.m[14] = mSecondMat.m[14];
			mSecondMesh->setTransform(mat);

			mSecondMat = mat;
			//----------------------------------------------------			
		}	
		if (mMenuModelClock->getMesh(i)->mName.compare("dakika") == 0)
		{
			//----------------------------------------------------
			mMinuteMesh = mMenuModelClock->getMesh(i);
			mMinuteMat = mMinuteMesh->getTransform();
			mMinuteMesh->applytransformToVertices();

			matrix mat;
			mat.makeIdentity();
			mat.m[12] = -mMinuteMat.m[12];
			mat.m[13] = -mMinuteMat.m[13];
			mat.m[14] = -mMinuteMat.m[14];
			mMinuteMesh->setTransform(mat);

			mMinuteMesh->applytransformToVertices();

			mat.m[12] = mMinuteMat.m[12];
			mat.m[13] = mMinuteMat.m[13];
			mat.m[14] = mMinuteMat.m[14];
			mMinuteMesh->setTransform(mat);

			mMinuteMat = mat;
			//----------------------------------------------------			
		}	
		if (mMenuModelClock->getMesh(i)->mName.compare("saat") == 0)
		{
			//----------------------------------------------------
			mHourMesh = mMenuModelClock->getMesh(i);
			mHourMat = mHourMesh->getTransform();
			mHourMesh->applytransformToVertices();

			matrix mat;
			mat.makeIdentity();
			mat.m[12] = -mHourMat.m[12];
			mat.m[13] = -mHourMat.m[13];
			mat.m[14] = -mHourMat.m[14];
			mHourMesh->setTransform(mat);

			mHourMesh->applytransformToVertices();

			mat.m[12] = mHourMat.m[12];
			mat.m[13] = mHourMat.m[13];
			mat.m[14] = mHourMat.m[14];
			mHourMesh->setTransform(mat);

			mHourMat = mat;
			//----------------------------------------------------			
		}	
		mMenuModelClock->getMesh(i)->setProgramSource(shaders::mVertexShaderMenuPropModern,shaderDB::getPostEffectedSource(shaders::mFragmentShaderMenuPropModern),3);

		/*if (mMenuModelClock->getMesh(i)->mName.compare("Circle.016-sub1") == 0)
		{
			mMenuModelClock->getMesh(i)->mLightingEnable = false;
		}*/
		
	}

	engine::getInstance()->mRenderer->mScene->addModel(mMenuModelClock);
}


void gui::render()
{
	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();

	mMenuModelTavan->getMesh(0)->activateProgram();
	glUniform3f(muPropEyePos, cam->mPosition.x, cam->mPosition.y, cam->mPosition.z);

    mMenuModelPicture->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

	mMenuModelTavan->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

	mMenuModelFloor->getMesh(0)->activateProgram();

	if (profileRepository::getDeviceQuality() != 0) // not a good device calculate lightview here
	{
		vec3 lDir = renderer::getInstance()->mScene->mLightDirection;
		lDir.normalize();
		vec3 pos;
		pos.set(0,0,0);
		renderer::getInstance()->mShadowMap->mLightView.lookAt(pos - lDir * 20.0, pos, vec3(0,1,0));
	}



	matrix lproj;
	lproj.makeOrtho(20.0f, 20.0f, 0.1f, 50.0f);
	matrix m = lproj * renderer::getInstance()->mShadowMap->mLightView;
	glUniformMatrix4fv(muLVPMatrix2, 1, GL_FALSE, m.m);
	glUniform3f(muEyePos, cam->mPosition.x, cam->mPosition.y, cam->mPosition.z);
	

	mMenuModelFloor->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);
	
	matrix orjlightproj = renderer::getInstance()->mShadowMap->mLightProj;
	renderer::getInstance()->mShadowMap->mLightProj = lproj;
	mMenuModelWalls->getMesh(0)->activateProgram();
	glUniform3f(muWallsEyePos, cam->mPosition.x, cam->mPosition.y, cam->mPosition.z);
	mMenuModelWalls->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);
	renderer::getInstance()->mShadowMap->mLightProj = orjlightproj;

	mMenuModelStaffs->getMesh(0)->activateProgram();
	glUniform3f(muStaffsEyePos, cam->mPosition.x, cam->mPosition.y, cam->mPosition.z);
	mMenuModelStaffs->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);

	int hour, min, sec;
	profileRepository::getTime(&hour, &min, &sec);

	if (hour >= 12)
	{
		hour -= 12;
	}
	sec *= -6; // 360 / 60 = 6
	min *= -6; // 360 / 60 = 6
	hour *= -30; // 360 / 12 = 30
	hour += (min / 12);
	{
		matrix mat;
		mat.rotateZ(mathUtil::degreesToRadians(sec));
		mSecondMesh->setTransform(mSecondMat * mat);
	}
	{
		matrix mat;
		mat.rotateZ(mathUtil::degreesToRadians(min));
		mMinuteMesh->setTransform(mMinuteMat * mat);
	}
	{
		matrix mat;
		mat.rotateZ(mathUtil::degreesToRadians(hour));
		mHourMesh->setTransform(mHourMat * mat);
	}
	mMenuModelClock->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);
 
	mMenuModelPrestige->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient,engine::getInstance()->mRenderer->mScene->mLightColor);
	
}

void gui::preRender()
{
#ifdef EXPORT_SHADOW_MAP
		mMenuModelStaffs->renderShadow(engine::getInstance()->mRenderer->mScene->getCamera(),
		engine::getInstance()->mRenderer->mScene->mLightDirection);

		mMenuModelClock->renderShadow(engine::getInstance()->mRenderer->mScene->getCamera(),
		engine::getInstance()->mRenderer->mScene->mLightDirection);
#else
		
#endif
	

	
}

void gui::onSurfaceChanged(int w, int h)
{
	mWidth = w;
	mHeight = h;

}

void gui::changeLang(std::string lang)
{
	//guiStrings::setLang(lang);

	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->onLanguageChanged();
	}

	engine::getInstance()->mGuiManager->calculateTextBounds();
}


void gui::enableMenu()
{
	mEnabled = true;
}

void gui::disableMenu()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->disable();
	}

	mEnabled = false;
}


baseMenu* gui::getMenu(MenuEnum menu)
{

	return menuList[(int)menu];
}

void gui::setMenu(MenuEnum menu)
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->disable();
	}
	menuList[menu]->enable();

	mCurrentMenu = menuList[menu];

	mCurrentMenuEnum = menu;

}

void gui::disableCurrentMenu()
{
	if (mCurrentMenu != NULL)
	{
		mCurrentMenu->disable();
		mCurrentMenu = NULL;
	}

}


void gui::refreshPictureTexture()
{
	bitmapPicture->load("assets/textures/teaminterface.png");

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	vec3 shirtColor((float)app->mProfile->mPriShirtColor.x / 255.0f,(float)app->mProfile->mPriShirtColor.y / 255.0f,(float)app->mProfile->mPriShirtColor.z / 255.0f);
	vec3 shortColor((float)app->mProfile->mPriShortColor.x / 255.0f,(float)app->mProfile->mPriShortColor.y / 255.0f,(float)app->mProfile->mPriShortColor.z / 255.0f);
	vec3 sockColor((float)app->mProfile->mPriSockColor.x / 255.0f,(float)app->mProfile->mPriSockColor.y / 255.0f,(float)app->mProfile->mPriSockColor.z / 255.0f);
	for (int x = 0; x < 512; x ++)
        for (int y = 0; y < 512; y ++)
        {
            int detectR, detectG, detectB, detectA;
			int R, G, B, A;
           
            
            bitmapPictureParts->getPixelColor(x, y, &detectR, &detectG, &detectB, &detectA);
			bitmapPicture->getPixelColor(x, y, &R, &G, &B, &A);

			if (detectB > 0)
			{
				bitmapPicture->setPixelColor(x,y,R*shirtColor.x,R*shirtColor.y,R*shirtColor.z,255);
			}
			else if (detectR > 0)
			{
				bitmapPicture->setPixelColor(x,y,R*shortColor.x,R*shortColor.y,R*shortColor.z,255);
			}
			else if (detectG > 0)
			{
				bitmapPicture->setPixelColor(x,y,R*sockColor.x,R*sockColor.y,R*sockColor.z,255);
			}
		}
            
		bitmapPicture->reloadGPUTexture();
		texture* text = new texture;
		text->setTextureID(bitmapPicture->textureId);
		mMenuModelPicture->getMesh(0)->setTexture(0, text);
}


void gui::createGui(int w, int h)
{
	float asd = pow(2.0, 0.25);
	LOGE("Gui Created");

	onSurfaceChanged(w, h);

	mChoosenFontSize = (h * renderer::getInstance()->mDensity + 1) * 0.04f;
	mSmallFontSize = (mChoosenFontSize * 3) / 4;
	//mBigFontSize = (mChoosenFontSize * 12) / 3;
	mBiggerFontSize = (mChoosenFontSize * 6) / 4;

    //if (mBigFontSize > 256)
      //  mBigFontSize = 256;

	if (mChoosenFontSize != 0)
	{
		mNormalFont->load("assets/fonts/arialbd.ttf", mChoosenFontSize);		
	}
	if (mSmallFontSize != 0)
	{
		mSmallFont->load("assets/fonts/arialbd.ttf", mSmallFontSize);		
	}
	/*if (mBigFontSize != 0)
	{
		mBigFont->load("assets/fonts/arialbd.ttf", mBigFontSize);		
	}*/
	if (mBiggerFontSize != 0)
	{
		mBiggerFont->load("assets/fonts/arialbd.ttf", mBiggerFontSize);		
	}


	menuList[0] = new mainMenu(w, h);
	menuList[1] = new profileMenu(w, h);
	menuList[2] = new bestGoalsMenu(w, h);
	menuList[3] = new playMenu(w, h);
	menuList[4] = new storeMenu(w, h);
	
	

	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->mFont = mNormalFont;
		menuList[i]->mSmallFont = mSmallFont;
		menuList[i]->mBiggerFont = mBiggerFont;
		
		menuList[i]->createComponents();
	}

	mCurrentMenu = menuList[0];

	engine::getInstance()->mGuiManager->calculateTextBounds();
}

void gui::backPressed()
{
	if (mCurrentMenu != NULL)
		mCurrentMenu->back();
}

void gui::onScroll(float delta)
{
	if (mCurrentMenu != NULL)
	    mCurrentMenu->onScroll(delta);
}


void gui::update()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->update();
	}

}
void gui::updateData()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->updateData();
	}
}

