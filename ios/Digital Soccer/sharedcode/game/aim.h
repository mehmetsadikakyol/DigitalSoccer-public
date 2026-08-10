#pragma once

#include "../msA/Engine/engine.h"


class aim 
{
	
public:

	aim();

	void update(float scfdLenght, vec3 ballPos);
	
	void render();
	
	void load();

	matrix calculateTransform(float x, float y,float scfdLenght, vec3 ballPos);

	model* mAimModel;

	float mAimOffsetX;
	float mAimOffsetY;

	matrix mSecondaryMat;
};
