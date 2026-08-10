#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/util/bitmapInterface.h"
#include "../../msA/gui/verticalScrollBar.h"

#include "baseMenu.h"



class storeMenu : public baseMenu
{
	
public:

	 
	storeMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();


private:
	

public:


	button* buttonBack;

	panel* panelStoreBack;

	image* imageLineMiddle;

	image* imageHot;

	image* imageLines[4];
	button* buttonPurchases[6];
	label* labelPurchases[6];
	image* imagePurchases[6];
	image* imageGoldPurchases[6];

	label* labelTopInfo;
	label* labelBottomInfo;
    
    button* restorePurchases;
	
};
