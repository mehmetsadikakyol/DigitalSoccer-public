#pragma once

#include "../msA/Engine/engine.h"
#include "playerData.h"
#include <string>


class player : public playerData
{
	
public:

	
	player();

	void update();
	
	void render();
	
	void renderShadow();
	
	void load();

	void getPropertiesFromProfile();

	
	std::wstring mNickName;
	int mShirtNumber;
	
	float mShotStartAngle;
	bool mPlayerDone;

	float mPreAnimationLenght;

	float mPreAnimationStartOffset;
};
