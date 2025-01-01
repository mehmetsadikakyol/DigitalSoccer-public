#pragma once

#include "../msA/Engine/engine.h"
#include "../msA/Gui/image.h"


class timer 
{
	
public:

	
	timer();

	void update();
	
	void render();
	
	void load();

	float mTime;
	
	image* mImage;

	drawableSurface* mImlec;
	
	GLuint mTextureID2;

	GLint mTextureLocation2;
	
	GLint uTime;
	
	bool mEnabled;
	
	float mTimeLimit;
	
	program *mProgramObject;

	program *mProgramObjectImlec;

};
