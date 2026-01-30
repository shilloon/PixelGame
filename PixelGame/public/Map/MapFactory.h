#pragma once

#include "Map.h"
#include <memory>
#include <string>

/*
	
	맵 이름으로 맵 인스턴스 생성

*/

class MapFactory {

public:

	static std::unique_ptr<Map> CreateMap(const std::string& mapName);

};
