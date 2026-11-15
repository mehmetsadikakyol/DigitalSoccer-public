#pragma once

#include "../msA/Engine/engine.h"



class scoreBoard 
{
	
public:

	
	scoreBoard();
	
	void render();
	
	void load();

	
	
	

	image* numberImages[10];
	
	image* starImage;
    
    image* strikeImage;

	image* meterImage;

	image* dotImage;


	
};
