
#include "mainMenu.h"



baseMenu::baseMenu(int w, int h)
{
	mWidth = w;
	mHeight = h;

	mEnabled = true;

	mTextColor[0] = 1.0;
	mTextColor[1] = 1.0;
	mTextColor[2] = 1.0;
	mTextColor[3] = 1.0;

	mDownTextColor[0] = 1.0;
	mDownTextColor[1] = 1.0;
	mDownTextColor[2] = 1.0;
	mDownTextColor[3] = 1.0;
	

	mDisabledTextColor[0] = 0.4;
	mDisabledTextColor[1] = 0.4;
	mDisabledTextColor[2] = 0.4;
	mDisabledTextColor[3] = 0.7;





	mFont = NULL;
}

void baseMenu::resizeImage(float height, float aspect, float centerx, float centery, image* img)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	img->resize(x, y, width , height);
}

void baseMenu::resizeButton(float height, float aspect, float centerx, float centery, button* but)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	but->resize(x, y, width , height);
}

void baseMenu::refreshLabel(float centerx, label* lbl)
{
	float w,h;
	lbl->mFont->getTextSize(lbl->mText, &w, &h);

	float width = w / (float)mWidth;
	float height = h / (float)mHeight;

	float x = centerx - width * 0.5;

	lbl->mLeft = x;
}

label* baseMenu::createLabel(font* pfont, float centerx, float centery, std::string text, bool pressable)
{
	float w,h;
	pfont->getTextSize(text, &w, &h);

	float width = w / (float)mWidth;
	float height = h / (float)mHeight;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	label* b = new label(x, y, text.c_str());
	b->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	if (pressable)
		b->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	else
		b->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);

	b->setDisabledTextColor(mDisabledTextColor[0], mDisabledTextColor[1], mDisabledTextColor[2], mDisabledTextColor[3]);

	b->mFont = pfont;
	engine::getInstance()->mGuiManager->addComponent(b);

	return b;
}

label* baseMenu::createLabel(font* pfont, float centerx, float centery, std::vector<std::string> texts, bool pressable)
{
	float w = 0.0f;
	float h = 0.0f;

	for (int i = 0; i < texts.size(); i++)
	{
		float lw, lh;
		pfont->getTextSize(texts[i], &lw, &lh);

		if (lw>w)
			w=lw;
		if (lh>h)
			h=lh;
	}
	

	

	float width = w / (float)mWidth;
	float height = h / (float)mHeight;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	label* b = new label(x, y, texts);

	for (int i = 0; i < texts.size(); i++)
	{
		float lw, lh;
		pfont->getTextSize(texts[i], &lw, &lh);
		float offset = ((w - lw) * 0.5f);
		b->mLineOffsets.push_back(offset);

	}

	b->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	if (pressable)
		b->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	else
		b->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);

	b->setDisabledTextColor(mDisabledTextColor[0], mDisabledTextColor[1], mDisabledTextColor[2], mDisabledTextColor[3]);

	b->mFont = pfont;
	engine::getInstance()->mGuiManager->addComponent(b);

	return b;
}

void baseMenu::refreshLabel(label* lab, float centerx, float centery, std::vector<std::string> texts)
{
	float w = 0.0f;
	float h = 0.0f;

	for (int i = 0; i < texts.size(); i++)
	{
		float lw, lh;
		lab->mFont->getTextSize(texts[i], &lw, &lh);

		if (lw>w)
			w=lw;
		if (lh>h)
			h=lh;
	}
	

	

	float width = w / (float)mWidth;
	float height = h / (float)mHeight;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	lab->mMultipleText = texts;
	lab->mLeft = x;
	lab->mWidth = y;
	
	lab->mLineOffsets.clear();

	for (int i = 0; i < texts.size(); i++)
	{
		float lw, lh;
		lab->mFont->getTextSize(texts[i], &lw, &lh);
		float offset = ((w - lw) * 0.5f);
		lab->mLineOffsets.push_back(offset);

	}
	
}

image* baseMenu::createImage(float height, float aspect, float centerx, float centery, float depth, std::string fileName)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	image* b = new image(x, y, width , height, depth);
	b->setTextureName(0, fileName);
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

image* baseMenu::createColoredImage(float height, float aspect, float centerx, float centery, float depth, std::string fileName)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	image* b = new image(x, y, width , height, depth);
	b->mColored = true;
	b->setTextureName(0, fileName);
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

stepProgressBar* baseMenu::createStepProgressBar(float height, float aspect, float centerx, float centery, float depth)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	stepProgressBar* b = new stepProgressBar(x, y, width , height, depth);
	
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

panel* baseMenu::createPanel(float height, float aspect, float centerx, float centery, float depth, bool enableonpause)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	panel* b = new panel(x, y, width , height, depth, enableonpause);
	
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

button* baseMenu::createButton(float height, float aspect, float centerx, float centery, float depth, std::string fileName, std::string downFileName, std::string disableFileName, bool colored)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	button* b = new button(x, y, width , height, depth, "");
	b->setTextureName(0, fileName);
	b->setDownTextureName(downFileName);
	b->mDisabledTextureName = disableFileName;
	b->mColored = colored;

	b->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	b->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	b->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

tapButton* baseMenu::createTapButton(float height, float aspect, float centerx, float centery, float depth, std::string fileName, std::string downFileName)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	tapButton* b = new tapButton(x, y, width , height, depth, "");
	b->setTextureName(0, fileName);
	b->setDownTextureName(downFileName);
	b->mDisabledTextureName = fileName;

	b->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	b->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	b->setDisabledTextColor(mDisabledTextColor[0], mDisabledTextColor[1], mDisabledTextColor[2], mDisabledTextColor[3]);


	b->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

button* baseMenu::createGameButton(float height, float aspect, float centerx, float centery, float depth)
{

	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	button* b = new button(x, y, width , height, depth, "");
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

void baseMenu::update()
{

}

void baseMenu::onScroll(float delta)
{
}

void baseMenu::updateData()
{

}
