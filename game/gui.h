#pragma once

#include "../msA/Engine/engine.h"
#include "../msA/Graphics/uniform.h"
#include "../msA/Graphics/emitter.h"
#include "menu/baseMenu.h"
#include "menu/mainMenu.h"
#include "menu/profileMenu.h"
#include "menu/bestGoalsMenu.h"
#include "menu/playMenu.h"
#include "menu/storeMenu.h"
#include "../msA/Util/bitmapInterface.h"




class gui 
{
	
public:

	enum MenuEnum
		{
				MainMenu				= 0,
				ProfileMenu				= 1,
				BestGoalsMenu			= 2,
				PlayMenu				= 3,
				StoreMenu				= 4,
				MENU_COUNT				= 5,

		};
	 
	gui();

	void update();
	
	void createGui(int w, int h);

	void onSurfaceCreated();

	void onSurfaceChanged(int w, int h);

	void enableMenu();

	void disableMenu();

	void setMenu(MenuEnum menu);

	void disableCurrentMenu();

	baseMenu* getMenu(MenuEnum menu);

	void changeLang(std::string lang);

	void render();

	void backPressed();

	void onScroll(float delta);

	void updateData();

	void load();

	void preRender();

	model* mMenuModelFloor;
	model* mMenuModelTavan;
	model* mMenuModelStaffs;
	model* mMenuModelWalls;
	model* mMenuModelClock;
	model* mMenuModelPrestige;
	model* mMenuModelPicture;

	mesh* mSecondMesh;
	matrix mSecondMat;

	mesh* mMinuteMesh;
	matrix mMinuteMat;

	mesh* mHourMesh;
	matrix mHourMat;

	GLuint muLVPMatrix2;
	GLuint muEyePos;
	GLuint muPropEyePos;
	GLuint muStaffsEyePos;
	GLuint muWallsEyePos;

	MenuEnum mCurrentMenuEnum;
	
private:
	
	

	bool mEnabled;
	bool mSurfaceCreated;

	int mWidth;
	int mHeight;

	int mChoosenFontSize;
	int mSmallFontSize;
	//int mBigFontSize;
	int mBiggerFontSize;



public:


	baseMenu* mCurrentMenu;

	baseMenu* menuList[MENU_COUNT];

	font* mNormalFont;
	font* mSmallFont;
	//font* mBigFont;
	font* mBiggerFont;
	

	bitmapInterface* bitmapPictureParts;
    
    bitmapInterface* bitmapPicture;

	void refreshPictureTexture();
};
