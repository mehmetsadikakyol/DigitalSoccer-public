#include "maps.h"

std::string mMapNames[MAX_MAPS];
std::string mMapCountryNames[MAX_MAPS];
vec2 mStageIndexCoordinates[MAX_MAPS][3];
std::string mStageIndexNames[MAX_MAPS][3];

void maps::init()
{

    mMapNames[0] = "PL";
	mMapCountryNames[0] = "Poland";

	mStageIndexCoordinates[0][0] = vec2(0.8613,0.2988); 
	mStageIndexCoordinates[0][1] = vec2(0.2871,0.4160); 
	mStageIndexCoordinates[0][2] = vec2(0.6523,0.4453); 

	mStageIndexNames[0][0] = "Bialystok";
	mStageIndexNames[0][1] = "Poznan";
	mStageIndexNames[0][2] = "Warszawa";


	mMapNames[1] = "JP";
	mMapCountryNames[1] = "Japan";

	mStageIndexCoordinates[1][0] = vec2(0.6796,0.5); 
	mStageIndexCoordinates[1][1] = vec2(0.5368,0.5473); 
	mStageIndexCoordinates[1][2] = vec2(0.6590,0.4480); 

	mStageIndexNames[1][0] = "Kanagawa";
	mStageIndexNames[1][1] = "Osoka";
	mStageIndexNames[1][2] = "Saitama";


	mMapNames[2] = "US";
	mMapCountryNames[2] = "United States";

	
	mStageIndexCoordinates[2][0] = vec2(0.0898,0.5429); 
	mStageIndexCoordinates[2][1] = vec2(0.5039,0.6093); 
	mStageIndexCoordinates[2][2] = vec2(0.8281,0.3710); 

	mStageIndexNames[2][0] = "Los Angeles";
	mStageIndexNames[2][1] = "Dallas";
	mStageIndexNames[2][2] = "New York";


	mMapNames[3] = "SC";
	mMapCountryNames[3] = "Scotland";

	mStageIndexCoordinates[3][0] = vec2(0.6738,0.7011); 
	mStageIndexCoordinates[3][1] = vec2(0.7832,0.4628); 
	mStageIndexCoordinates[3][2] = vec2(0.5312,0.7407); 

	mStageIndexNames[3][0] = "Edinburgh";
	mStageIndexNames[3][1] = "Aberdeen";
	mStageIndexNames[3][2] = "Glasgow";

	mMapNames[4] = "UA";
	mMapCountryNames[4] = "Ukraine";

	mStageIndexCoordinates[4][0] = vec2(0.9296,0.4707); 
	mStageIndexCoordinates[4][1] = vec2(0.4648,0.3535); 
	mStageIndexCoordinates[4][2] = vec2(0.8515,0.5429); 

	mStageIndexNames[4][0] = "Luhansk";
	mStageIndexNames[4][1] = "Kiev";
	mStageIndexNames[4][2] = "Donetsk";

	mMapNames[5] = "BE";
	mMapCountryNames[5] = "Belgium";

	mStageIndexCoordinates[5][0] = vec2(0.7656,0.4394); 
	mStageIndexCoordinates[5][1] = vec2(0.4648,0.3554); 
	mStageIndexCoordinates[5][2] = vec2(0.2070,0.2070); 

	mStageIndexNames[5][0] = "Liege";
	mStageIndexNames[5][1] = "Brussels";
	mStageIndexNames[5][2] = "Brugge";

	mMapNames[6] = "CN";
	mMapCountryNames[6] = "China";

	mStageIndexCoordinates[6][0] = vec2(0.8417,0.5998); 
	mStageIndexCoordinates[6][1] = vec2(0.7734,0.5449); 
	mStageIndexCoordinates[6][2] = vec2(0.7109,0.7734); 

	mStageIndexNames[6][0] = "Shanghai";
	mStageIndexNames[6][1] = "Nanjing";
	mStageIndexNames[6][2] = "Guangzhou";


	mMapNames[7] = "AR";
	mMapCountryNames[7] = "Argentina";

	mStageIndexCoordinates[7][0] = vec2(0.4785,0.2359); 
	mStageIndexCoordinates[7][1] = vec2(0.5644,0.2940); 
	mStageIndexCoordinates[7][2] = vec2(0.5996,0.3478); 

	mStageIndexNames[7][0] = "Cordoba";
	mStageIndexNames[7][1] = "Rosario";
	mStageIndexNames[7][2] = "Buenos Aires";


	mMapNames[8] = "NL";
	mMapCountryNames[8] = "Netherlands";

	mStageIndexCoordinates[8][0] = vec2(0.5429,0.7402); 
	mStageIndexCoordinates[8][1] = vec2(0.4257,0.4160); 
	mStageIndexCoordinates[8][2] = vec2(0.3378,0.5585); 

	mStageIndexNames[8][0] = "Eindhoven";
	mStageIndexNames[8][1] = "Amsterdam";
	mStageIndexNames[8][2] = "Rotterdam";


	mMapNames[9] = "CH";
	mMapCountryNames[9] = "Switzerland";

	mStageIndexCoordinates[9][0] = vec2(0.5605,0.35); 
	mStageIndexCoordinates[9][1] = vec2(0.3242,0.6718); 
	mStageIndexCoordinates[9][2] = vec2(0.3671,0.2756); 

	mStageIndexNames[9][0] = "Zurich";
	mStageIndexNames[9][1] = "Sion";
	mStageIndexNames[9][2] = "Basel";

	mMapNames[10] = "PT";
	mMapCountryNames[10] = "Portugal";

	mStageIndexCoordinates[10][0] = vec2(0.4335,0.125); 
	mStageIndexCoordinates[10][1] = vec2(0.4082,0.2265); 
	mStageIndexCoordinates[10][2] = vec2(0.315,0.6406); 

	mStageIndexNames[10][0] = "Braga";
	mStageIndexNames[10][1] = "Porto";
	mStageIndexNames[10][2] = "Lisbon";


	mMapNames[11] = "MX";
	mMapCountryNames[11] = "Mexico";

	mStageIndexCoordinates[11][0] = vec2(0.5800,0.5976); 
	mStageIndexCoordinates[11][1] = vec2(0.5195,0.4355); 
	mStageIndexCoordinates[11][2] = vec2(0.5468,0.6562); 

	mStageIndexNames[11][0] = "Pachuca";
	mStageIndexNames[11][1] = "Monterrey";
	mStageIndexNames[11][2] = "Mexico City";

	mMapNames[12] = "TR";
	mMapCountryNames[12] = "Turkey";

	mStageIndexCoordinates[12][0] = vec2(0.7167,0.3945); 
	mStageIndexCoordinates[12][1] = vec2(0.2207,0.3808); 
	mStageIndexCoordinates[12][2] = vec2(0.1757,0.3320); 

	mStageIndexNames[12][0] = "Trabzon";
	mStageIndexNames[12][1] = "Istanbul As";
	mStageIndexNames[12][2] = "Istanbul Eu";

	mMapNames[13] = "BR";
	mMapCountryNames[13] = "Brazil";

	mStageIndexCoordinates[13][0] = vec2(0.7148,0.5683); 
	mStageIndexCoordinates[13][1] = vec2(0.7675,0.6953); 
	mStageIndexCoordinates[13][2] = vec2(0.625,0.7519); 

	mStageIndexNames[13][0] = "Minas Gerais";
	mStageIndexNames[13][1] = "Rio de Janeiro";
	mStageIndexNames[13][2] = "Sao Paulo";

	mMapNames[14] = "RU";
	mMapCountryNames[14] = "Russia";

	mStageIndexCoordinates[14][0] = vec2(0.2070,0.6193); 
	mStageIndexCoordinates[14][1] = vec2(0.1347,0.4687); 
	mStageIndexCoordinates[14][2] = vec2(0.125,0.5488); 

	mStageIndexNames[14][0] = "Kazan";
	mStageIndexNames[14][1] = "Petersburg";
	mStageIndexNames[14][2] = "Moscow";

	mMapNames[15] = "FR";
	mMapCountryNames[15] = "France";


	mStageIndexCoordinates[15][0] = vec2(0.6367,0.5312); 
	mStageIndexCoordinates[15][1] = vec2(0.7890,0.7148); 
	mStageIndexCoordinates[15][2] = vec2(0.4785,0.25); 

	mStageIndexNames[15][0] = "Lyon";
	mStageIndexNames[15][1] = "Monaco";
	mStageIndexNames[15][2] = "Paris";

	mMapNames[16] = "IT";
	mMapCountryNames[16] = "Italy";

	mStageIndexCoordinates[16][0] = vec2(0.2714,0.1484); 
	mStageIndexCoordinates[16][1] = vec2(0.4804,0.4960); 
	mStageIndexCoordinates[16][2] = vec2(0.1699,0.2070); 

	mStageIndexNames[16][0] = "Milan";
	mStageIndexNames[16][1] = "Roma";
	mStageIndexNames[16][2] = "Turin";


	mMapNames[17] = "DE";
	mMapCountryNames[17] = "Germany";

	mStageIndexCoordinates[17][0] = vec2(0.7226,0.3203); 
	mStageIndexCoordinates[17][1] = vec2(0.2792,0.4472); 
	mStageIndexCoordinates[17][2] = vec2(0.5996,0.8632); 

	mStageIndexNames[17][0] = "Berlin";
	mStageIndexNames[17][1] = "Dortmund";
	mStageIndexNames[17][2] = "Munchen";

	mMapNames[18] = "GB";
	mMapCountryNames[18] = "England";

	mStageIndexCoordinates[18][0] = vec2(0.4882,0.3710); 
	mStageIndexCoordinates[18][1] = vec2(0.4414,0.4257); 
	mStageIndexCoordinates[18][2] = vec2(0.7050,0.6972); 

	mStageIndexNames[18][0] = "Manchester";
	mStageIndexNames[18][1] = "Liverpool";
	mStageIndexNames[18][2] = "London";

	mMapNames[19] = "ES";
	mMapCountryNames[19] = "Spain";

	mStageIndexCoordinates[19][0] = vec2(0.2324,0.7246); 
	mStageIndexCoordinates[19][1] = vec2(0.7968,0.3593); 
	mStageIndexCoordinates[19][2] = vec2(0.4140,0.4296); 

	mStageIndexNames[19][0] = "Sevilla";
	mStageIndexNames[19][1] = "Barcelona";
	mStageIndexNames[19][2] = "Madrid";

	mMapNames[20] = "DD";
	mMapCountryNames[20] = "Digital Dash";

	mStageIndexCoordinates[20][0] = vec2(0.5,0.5); 

	mStageIndexNames[20][0] = "FC Digital Dash";


	
}

int maps::getMapIndex(std::string countryCode)
{

    for (int i = 0; i < MAX_MAPS; i++)
    {
        if(mMapNames[i].compare(countryCode) == 0)
        {
            return i;
        }
    }
    return 1;

}

std::string maps::getCountryName(int index)
{
	return mMapCountryNames[index];
}


std::string maps::getMap(int index)
{
	return mMapNames[index];
}

vec2 maps::getStageIndexCoords(int index, int stageindex)
{
	return mStageIndexCoordinates[index][stageindex];
}

std::string maps::getStageIndexName(int index, int stageindex)
{
	return mStageIndexNames[index][stageindex];
}

