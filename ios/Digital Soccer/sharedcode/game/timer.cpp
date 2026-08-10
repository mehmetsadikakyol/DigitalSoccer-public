
#include "timer.h"
#include "../msA/Graphics/modelLoader.h"
#include "footballCraftApp.h"
#include "../msA/Graphics/shaderDB.h"
#include "../msA/Util/fileManager.h"


timer::timer()
{
	mTime = 0.0f;
		
	mEnabled = false;
	
	mTimeLimit = 5.0f;
	
	mImage = NULL;
	
}
	 
void timer::update()
{
	if (mEnabled)
	{
		footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
		if (!app->mGamePaused && app->mGameStatus == footballCraftApp::ShotDecideStatus && app->mGameMode != footballCraftApp::TutorialMode)
			mTime += engine::getInstance()->mRenderer->mDeltaTime;
		if (mTime > mTimeLimit && app->mGameStatus == footballCraftApp::ShotDecideStatus)
		{
			mTime = mTimeLimit;
			app->mShotConfirmed = true;
		}
	}
}
	
void timer::render()
{
	if (mImage == NULL)
	return;
	
	
	
	footballCraftApp* app = dynamic_cast<footballCraftApp*>(engine::getInstance()->mGame);
	
	if (app->mGameStatus != footballCraftApp::ShotDecideStatus)
		return;

	if (app->mGameMode == footballCraftApp::TutorialMode)
		return;
	
	glEnable(GL_BLEND);  
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
	glUseProgram(mImage->mProgram);     
	glUtil::checkGlError("glUseProgram"); 
		
	if(mImage->mDisableDepth)
		glDisable( GL_DEPTH_TEST );
			
	glUniform1f(uTime, (mTime / mTimeLimit));
		
	glActiveTexture(GL_TEXTURE0);
	glUniform1i(mImage->mTextureLocation[0], 0);
	glBindTexture(GL_TEXTURE_2D, mImage->getTexture(0)->getTextureID());

 
	glActiveTexture(GL_TEXTURE1); 
	glUniform1i(mTextureLocation2, 1);		 
	glBindTexture(GL_TEXTURE_2D, mTextureID2);  
		

	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mImage->getVertices());
   	glUtil::checkGlError("glVertexAttribPointer");
    glEnableVertexAttribArray(mProgramObject->maPositionHandle);
    glUtil::checkGlError("glEnableVertexAttribArray");
    
		 
	glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mImage->getVertices()[3]));
   	glUtil::checkGlError("glVertexAttribPointer");
    glEnableVertexAttribArray(mProgramObject->maTextureHandle);
    glUtil::checkGlError("glEnableVertexAttribArray");
	
			
	glDrawArrays(GL_TRIANGLES, 0, 6);   
	glUtil::checkGlError("glDrawArrays");
		
	glEnable(GL_DEPTH_TEST);



	mImlec->mAngle = (mTime / mTimeLimit) * mathUtil::degreesToRadians(360.0f);
	mImlec->applySurfaceTransform();
	mImlec->render(renderer::getInstance()->mScene->getCamera());
}
	
void timer::load()
{
	float w = engine::getInstance()->mRenderer->mWidth;
	float h = engine::getInstance()->mRenderer->mHeight;
	
	float ww = (0.14f * h) / w;
	
	if (mImage == NULL)
	{
		mImage =  new image(0.025, 0.015f, ww, 0.14f, 0.04f);
		mImage->setTextureName(0, "assets/textures/timer.png");
	}
	
	
	 
	mProgramObject = shaderDB::createProgram(shaders::mVertexShaderSurface, shaders::mFragmentShaderTimer, 2); 

	mImage->mProgram = mProgramObject->mProgramId;
	
	if (mImage->mProgram == 0) 
	{    
		//LOGE("cant load shader:\n");
		return;   
	}   
		
	
	mProgramObject->maPositionHandle = glGetAttribLocation(mImage->mProgram, "aPosition");   
	glUtil::checkGlError("glGetAttribLocation aPosition");    
			
			
	mProgramObject->maTextureHandle = glGetAttribLocation(mImage->mProgram, "aTextureCoord");  
	glUtil::checkGlError("glGetAttribLocation aTextureCoord");  
		
	 
	mImage->setTexture(0, fileManager::loadTexture("assets/textures/timer.png"));
	mImage->mTextureLocation[0] = glGetUniformLocation(mImage->mProgram, "sTexture");
	
	mTextureID2 = fileManager::loadTexture("assets/textures/timer2.png")->getTextureID();
	mTextureLocation2 = glGetUniformLocation(mImage->mProgram, "sTexture2");

	uTime = glGetUniformLocation(mImage->mProgram, "uTime");

	mImlec = new drawableSurface(mImage->mLeft, mImage->mTop, mImage->mWidth, mImage->mHeight, mImage->mDepth - 0.02);
	mImlec->setTexture(0, fileManager::loadTexture("assets/textures/timerimlec.png"));


	mProgramObjectImlec = shaderDB::createProgram(shaders::mVertexShaderSurface, shaders::mFragmentShaderSurface, 2); 
	mImlec->mProgramObject = mProgramObjectImlec;
	mImlec->mProgram = mProgramObjectImlec->mProgramId;
	mImlec->mPivot.set(0, 0.1445f);

	mImlec->mTextureLocation[0] = glGetUniformLocation(mImlec->mProgram, "sTexture");

}
