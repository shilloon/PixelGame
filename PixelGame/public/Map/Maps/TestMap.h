#pragma once

#include "../Map.h"

// LSP
class TestMap : public Map {

public:

	TestMap();
	~TestMap() override = default;

	void LoadMap() override;

};