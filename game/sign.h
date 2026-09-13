#pragma once

#include "../msA/Engine/engine.h"


class sign 
{
	
public:

	sign();

	void update(float scfdLenght, vec3 ballPos);
	
	void load();

	image* mSignImage;

	float mSignYawAngle;
};
