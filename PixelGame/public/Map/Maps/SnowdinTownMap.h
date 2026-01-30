#pragma once

#include "../Map.h"

class SnowdinTownMap : public Map {

public:

	SnowdinTownMap();
	~SnowdinTownMap() override = default;

	void LoadMap() override;

};