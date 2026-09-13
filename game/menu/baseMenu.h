#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/font.h"
#include "../../msA/Gui/tapButton.h"
#include "../../msA/Gui/progressBar.h"
#include "../../msA/Gui/panel.h"
#include "../../msA/Gui/stepProgressBar.h"




class baseMenu
{
	
public:

	 
	baseMenu(int w, int h);

	virtual void update();

	virtual void enable() = 0;

	virtual void disable() = 0;
	
	virtual void createComponents() = 0;

	virtual void onLanguageChanged() = 0;

	virtual void back() = 0;

	virtual void onScroll(float delta);

	virtual void updateData();

	button* createButton(float height, float aspect, float centerx, float centery, float depth, std::string fileName, std::string downFileName, std::string disableFileName = "", bool colored = false);

	tapButton* createTapButton(float height, float aspect, float centerx, float centery, float depth, std::string fileName, std::string downFileName);

	button* createGameButton(float height, float aspect, float centerx, float centery, float depth);

	image* createImage(float height, float aspect, float centerx, float centery, float depth, std::string fileName);

	image* createColoredImage(float height, float aspect, float centerx, float centery, float depth, std::string fileName);
	
	void refreshLabel(label* lab, float centerx, float centery, std::vector<std::string> texts);

	panel* createPanel(float height, float aspect, float centerx, float centery, float depth, bool enableonpause = true);

	stepProgressBar* createStepProgressBar(float height, float aspect, float centerx, float centery, float depth);

	label* createLabel(font* pfont, float centerx, float centery, std::string text, bool pressable = false);

	label* createLabel(font* pfont, float centerx, float centery, std::vector<std::string> texts, bool pressable = false);

	void refreshLabel(float centerx, label* lbl);

	void resizeImage(float height, float aspect, float centerx, float centery, image* img);

	void resizeButton(float height, float aspect, float centerx, float centery, button* but);

	int mWidth;
	int mHeight;

	bool mEnabled;

	float mTextColor[4];
	float mDownTextColor[4];
	float mDisabledTextColor[4];

	font* mFont;
	font* mSmallFont;
	font* mBiggerFont;
	

private:
	


public:


	

};
