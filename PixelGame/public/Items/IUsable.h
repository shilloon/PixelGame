#pragma once

#include "IItem.h"

class Character;

// ISP - 사용 가능 아이템

class IUsable : public IItem {

public:

	virtual ~IUsable() = default;

	// 아이템 사용
	virtual void Use(Character* target) = 0;

	bool IsUsable() const override { return true; }

};