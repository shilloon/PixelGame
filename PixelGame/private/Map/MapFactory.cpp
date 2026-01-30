#include "../public/Map/MapFactory.h"
#include "../public/Map/Maps/RuinsMap.h"
#include "../public/Map/Maps/SnowdinMap.h"
#include "../public/Map/Maps/SnowdinTownMap.h"
#include "../public/Map/Maps/WaterfallMap.h"
#include <iostream>

std::unique_ptr<Map> MapFactory::CreateMap(const std::string& mapName)
{
	
	std::cout << "\n[MapFactory] Creating Map: " << mapName << std::endl;

	if (mapName == "Ruins") {

		return std::make_unique<RuinsMap>();

	}
	else if (mapName == "Snowdin") {

		return std::make_unique<SnowdinMap>();

	}
	else if (mapName == "Snowdin Town") {

		return std::make_unique<SnowdinTownMap>();

	}
	else if (mapName == "Waterfall") {

		return std::make_unique<WaterfallMap>();

	}
	else {

		std::cout << "[MapFactory] Unknown map: " << mapName << ", loading Ruins as default." << std::endl;
		return std::make_unique<RuinsMap>();

	}
}
