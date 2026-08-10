#pragma once

#include "../msA/Engine/engine.h"
#include <string>


class targetModel 
{
	
public:

	
	targetModel();

	void update();
	
	void render();
	
	void load();

	model* mTargetModel;
	

	vec3 mPos;
	
	float mAngle;
	
	float mScale;

};
