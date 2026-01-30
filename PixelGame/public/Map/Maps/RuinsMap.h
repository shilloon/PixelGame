#pragma once

#include "../Map.h"

/* =================
*		ÆóÇã
   ================= */

class RuinsMap : public Map {

public:

	RuinsMap();
	~RuinsMap() override = default;

	void LoadMap() override;

};