
#include "playerData.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Graphics/shaderDB.h"
#include "footballCraftApp.h"


playerData::playerData()
{


	mShortColor1.set(255,255,255);
	mShortColor2.set(255,255,255);
	mShirtColor1.set(255,255,255);
	mShirtColor2.set(255,255,255);
	mShirtColor3.set(255,255,255);
	mSockColor1.set(255,255,255);
	mSockColor2.set(255,255,255);
	mHairColor1.set(255,255,255);



	mSkinType = 0;
	mHairType = 0;
	mShortType = 0;
	mShirtType = 0;
	mSockType = 0;
	mShoeType = 0;
	mBallType = 0;

	mPlayerType = UserPlayer;

	mActiveAnimationState = transformable::PLAY;
	mAnimationTime = 0.0f;
	mActiveAnimation = 0;
	mSecondAnimation = -1;
	mAnimationRatio = 0.0f;

}
