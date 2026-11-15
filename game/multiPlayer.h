#pragma once

#include "../msA/Engine/engine.h"
#include "playerData.h"
#include <string>


class multiPlayer : public playerData
{
	
public:

	
	multiPlayer();
	
	std::wstring mNickName;
	std::wstring mTeamName;
	int mShirtNumber;
	
};
