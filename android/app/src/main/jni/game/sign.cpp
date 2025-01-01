
#include "sign.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"


sign::sign()
{
	
}
	 
void sign::update(float scfdLenght, vec3 ballPos)
{

	//footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);

	//float angle = atan2(ballPos.x, (scfdLenght / 2.0f) - ballPos.z);

	/*matrix mat1;
	matrix mat2;
	matrix mat;
	float ang2 = -mSignYawAngle - mathUtil::radiansToDegrees(-angle);
	mat1.rotateY(mathUtil::degreesToRadians(ang2)); 
	mat2.rotateX(mathUtil::degreesToRadians(6.0f));

	mat = mat1 * mat2;
	mat.m[12] = ballPos.x + sin(angle) * (app->mBall->mDepthOffset);      
	mat.m[13] = ballPos.y + 0.12f + app->mBall->mHeightOffset;
	mat.m[14] = ballPos.z - cos(angle) * (app->mBall->mDepthOffset);

	mSignModel->setTransform(mat);*/

}
	

	
void sign::load()
{
	float w = engine::getInstance()->mRenderer->mWidth;
	float h = engine::getInstance()->mRenderer->mHeight;
	
	
	float ww = (0.2667f * h) / w;
	
	//LOGE("sign w = %f", w);
	//LOGE("sign ww = %f", ww);
	//LOGE("sign res = %f", ( 0.5f - ((ww / w) / 2.0f)));
	
	
	mSignImage = new image( 0.5f - (ww / 2.0f), 0.45f, ww, 0.2667f, 50.0f);
    mSignImage->setTextureName(0, "assets/textures/sign.png");       
    engine::getInstance()->mGuiManager->addComponent(mSignImage);
    mSignImage->mVisible = false;
	
	
}
