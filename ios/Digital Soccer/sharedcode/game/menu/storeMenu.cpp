
#include "storeMenu.h"
#include "../footballCraftApp.h"
#include "../../msA/Util/profileRepository.h"
#include "../../msA/Util/flags.h"
#include "../../msA/Util/stringUtil.h"
#include <sstream>
#include "../../msA/Graphics/shaderDB.h"


void storemenuback_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->mProfile->saveProfile();

	app->mGui->setMenu(gui::ProfileMenu);

}

void restore_click(float x, float y, float u, float v)
{
    
    footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
    
    app->reqRestorePurchases = 1;
  
    
}


void purchaseitem1_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->reqInAppProduct = 1;
	#if defined(IS_ANDROID) //pirpir
	engine::getInstance()->pause();
	shaderDB::setScreenFactor(1.0);
	#endif
}

void purchaseitem2_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->reqInAppProduct = 2;
	#if defined(IS_ANDROID) //pirpir
	engine::getInstance()->pause();
	shaderDB::setScreenFactor(1.0);
	#endif
}

void purchaseitem3_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->reqInAppProduct = 3;
	#if defined(IS_ANDROID)//pirpir
	engine::getInstance()->pause();
	shaderDB::setScreenFactor(1.0);
	#endif
}

void purchaseitem4_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->reqInAppProduct = 4;
	#if defined(IS_ANDROID) //pirpir
	engine::getInstance()->pause();
	shaderDB::setScreenFactor(1.0);
	#endif

}

void purchaseitem5_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);


	app->reqInAppProduct = 5;
	#if defined(IS_ANDROID)//pirpir
	engine::getInstance()->pause();
	shaderDB::setScreenFactor(1.0);
	#endif
}

void purchaseitem6_click(float x, float y, float u, float v)
{

	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	app->reqInAppProduct = 6;
	#if defined(IS_ANDROID) //pirpir
	engine::getInstance()->pause();
	shaderDB::setScreenFactor(1.0);
	#endif

}


storeMenu::storeMenu(int w, int h):
	baseMenu(w, h)
{

}

void storeMenu::createComponents()
{
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	float h = 0.5f;
	float w = ((h * (float)mHeight) * 1.0f) / (float)mWidth;

	float pHei = 0.09f;
	float wid = (pHei / renderer::getInstance()->mRatio ) * 1.5f ;
  
    
	buttonBack = createButton(pHei, 1.5f, wid * 0.5f ,  pHei * 0.5, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
	buttonBack->setIconTextureName("assets/gui/images/back.png", 0.8, 0.0);
	buttonBack->mClick = storemenuback_click;
    
    restorePurchases = createButton(pHei, 0.2 * renderer::getInstance()->mRatio / pHei, wid * 1.05 + 0.1f ,  pHei * 0.5, 0.07f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
    restorePurchases->mText = "Restore No-Ads";
    restorePurchases->mClick = restore_click;

	panelStoreBack = new panel(0.15f, 0.12f, 0.7f, 0.7f, 0.01f );	
	engine::getInstance()->mGuiManager->addComponent(panelStoreBack);

	labelTopInfo= createLabel(mFont,  0.5f, 0.045, "Market");
	labelBottomInfo= createLabel(mFont,  0.5f, 0.925, "Note : Any of the purchases will remove advertisements!");

	float lineh = 1.0 / mHeight;	
	float lw = lineh / renderer::getInstance()->mRatio;

	imageLineMiddle =  new image(panelStoreBack->mLeft , panelStoreBack->mTop + panelStoreBack->mHeight * 0.5, panelStoreBack->mWidth , lineh, 0.003);
	imageLineMiddle->setTextureName(0, "assets/gui/images/line.png");
	engine::getInstance()->mGuiManager->addComponent(imageLineMiddle);


	for (int i = 0; i < 6; i++)
	{
		float partw = (panelStoreBack->mWidth / 3.0f);
		float parth = (panelStoreBack->mHeight / 2.0f);
		float wstart = panelStoreBack->mLeft + (i % 3) * partw;
		float hstart = panelStoreBack->mTop + (i / 3) * parth;
			
		if (i != 0 && i != 3)
		{
			int index = i - 1;
			if (i >= 3)
				index --;

			imageLines[index]  =  new image(wstart , hstart + 0.04, lw , parth - 0.08, 0.003);
			imageLines[index]->setTextureName(0, "assets/gui/images/line.png");		
			engine::getInstance()->mGuiManager->addComponent(imageLines[index]);
		}

		std::stringstream samount;
		buttonPurchases[i] = createButton(0.08, 2.8, wstart + partw * 0.5f, hstart + parth - 0.06, 0.003f,  "assets/gui/images/gbutton.png", "assets/gui/images/gbuttondown.png");
		
		if (i == 0)
		{
			buttonPurchases[i]->mText = "Tier 2";
			samount << "125000";
			imagePurchases[i] = createImage(0.08, 1.0, wstart + partw * 0.5f ,  hstart + parth * 0.5f - 0.02, 0.003f,  "assets/gui/images/gold.png");

			buttonPurchases[i]->mClick = purchaseitem1_click;
		}
		if (i == 1)
		{
			buttonPurchases[i]->mText = "Tier 4";
			samount << "250000";
			imagePurchases[i] = createImage(0.1, 1.0, wstart + partw * 0.5f ,  hstart + parth * 0.5f - 0.02, 0.003f,  "assets/gui/images/gold2.png");

			buttonPurchases[i]->mClick = purchaseitem2_click;
		}
		if (i == 2)
		{
			buttonPurchases[i]->mText = "Tier 7";
			samount << "500000";
			imagePurchases[i] = createImage(0.13, 1.0, wstart + partw * 0.5f ,  hstart + parth * 0.5f - 0.02, 0.003f,  "assets/gui/images/gold3.png");

			buttonPurchases[i]->mClick = purchaseitem3_click;
		}
		if (i == 3)
		{
			buttonPurchases[i]->mText = "Tier 16";
			samount << "1250000";
			imagePurchases[i] = createImage(0.1, 1.0, wstart + partw * 0.5f ,  hstart + parth * 0.5f - 0.02, 0.003f,  "assets/gui/images/gold4.png");

			buttonPurchases[i]->mClick = purchaseitem4_click;
		}
		if (i == 4)
		{
			buttonPurchases[i]->mText = "Tier 30";
			samount << "2500000";
			imagePurchases[i] = createImage(0.14, 1.0, wstart + partw * 0.5f ,  hstart + parth * 0.5f - 0.02, 0.006f,  "assets/gui/images/gold5.png");

			buttonPurchases[i]->mClick = purchaseitem5_click;

		}
		if (i == 5)
		{
			buttonPurchases[i]->mText = "Tier 51";
			samount << "5000000";
			imagePurchases[i] = createImage(0.13, 1.0, wstart + partw * 0.5f ,  hstart + parth * 0.5f - 0.02, 0.003f,  "assets/gui/images/gold6.png");

			buttonPurchases[i]->mClick = purchaseitem6_click;
		}
		
	
		labelPurchases[i] = createLabel(mFont, wstart + partw * 0.5f, hstart + 0.05, samount.str());
		labelPurchases[i]->setTextColor(1.0, 0.86, 0.54, 1.0);

		float tw,th;
		mFont->getTextSize(samount.str(), &tw, &th);
		tw /= mWidth;

		imageGoldPurchases[i] = createImage(0.04, 1.0, wstart + partw * 0.5f, hstart + 0.05, 0.003f,  "assets/gui/images/gold.png");
		imageGoldPurchases[i]->mLeft = labelPurchases[i]->mLeft + tw * 1.1;
		imageGoldPurchases[i]->resize(imageGoldPurchases[i]->mLeft,imageGoldPurchases[i]->mTop,imageGoldPurchases[i]->mWidth,imageGoldPurchases[i]->mHeight);
	

	
	}

	float partw = (panelStoreBack->mWidth / 3.0f);
	float parth = (panelStoreBack->mHeight / 2.0f);
	float wstart = panelStoreBack->mLeft + (4 % 3) * partw;
	float hstart = panelStoreBack->mTop + (4 / 3) * parth;

	float imghw = 0.12 / renderer::getInstance()->mRatio;
	imageHot = createImage(0.12, 1.0, wstart + imghw * 0.55 ,  hstart + parth * 0.3f , 0.001f,  "assets/gui/images/hot.png");




	disable();
}

void storeMenu::onLanguageChanged()
{	


}


void storeMenu::enable()
{
	if (!mEnabled) 
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);		
		mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mEnabled = true;
		men->imageTopBack->mVisible = true;	
		men->imageBottomBack->mVisible = true;	
		men->imageGold->mVisible = true;	
		men->labelGold->mVisible = true;	

		men->updateGoldLabel();

		buttonBack->mVisible = true;
		panelStoreBack->mVisible = true;	
		labelTopInfo->mVisible = true;
#ifndef IS_IOS
		labelBottomInfo->mVisible = true;
#endif
		imageLineMiddle->mVisible = true;
		imageHot->mVisible = true;
        
#ifdef IS_IOS
        //if (app->mProfile->mProVersion == 0)
          //  restorePurchases->mVisible = true;
#endif
	
		for (int i = 0; i < 6; i++)
		{
		
			if (i != 0 && i != 3)
			{
				int index = i - 1;
				if (i >= 3)
					index --;

				imageLines[index]->mVisible = true;				
			}

			buttonPurchases[i]->mVisible = true;
			labelPurchases[i]->mVisible = true;
			imagePurchases[i]->mVisible = true;
			imageGoldPurchases[i]->mVisible = true;
		}
		
	}
}

void storeMenu::disable()
{
	if (mEnabled)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);		
		mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		mEnabled = false;

		men->imageTopBack->mVisible = false;
		men->imageBottomBack->mVisible = false;	
		men->imageGold->mVisible = false;	
		men->labelGold->mVisible = false;
        

		men->updateGoldLabel();

		buttonBack->mVisible = false;	
		panelStoreBack->mVisible = false;	
		labelTopInfo->mVisible = false;	
		labelBottomInfo->mVisible = false;	
		imageLineMiddle->mVisible = false;
		imageHot->mVisible = false;
        
        restorePurchases->mVisible = false;
	
		for (int i = 0; i < 6; i++)
		{
		
			if (i != 0 && i != 3)
			{
				int index = i - 1;
				if (i >= 3)
					index --;

				imageLines[index]->mVisible = false;				
			}

			buttonPurchases[i]->mVisible = false;	
			labelPurchases[i]->mVisible = false;
			imagePurchases[i]->mVisible = false;
			imageGoldPurchases[i]->mVisible = false;
		}
		
	}
}

void storeMenu::back()
{
	storemenuback_click(0, 0, 0, 0);
}



