#pragma once

#include "../Map.h"

class WaterfallMap : public Map {

public:

	WaterfallMap();
	~WaterfallMap() override = default;

	void LoadMap() override;

};