#pragma once

#include <string>
#include "../msA/Util/vec2.h"


#define MAX_MAPS 21
#define MAX_STAGES 182

class maps{

public:
	
	static void init();

	static int getMapIndex(std::string  countryCode);

	static std::string getMap(int index);

	static std::string getCountryName(int index);

	static vec2 getStageIndexCoords(int index, int stageindex);

	static std::string getStageIndexName(int index, int stageindex);

};
