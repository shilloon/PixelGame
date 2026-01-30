#pragma once

#include "../Map.h"

class SnowdinMap : public Map {

public:

	SnowdinMap();
	~SnowdinMap() override = default;

	void LoadMap() override;

};