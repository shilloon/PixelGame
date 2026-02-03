#pragma once

#include "IItem.h"

class Character;

// 장비 타입
enum class EquipmentSlot {

	Weapon,
	Armor

};

// ISP - 장착 가능한 아이템
class IEquipable : public IItem {

protected:

	EquipmentSlot slot;
	int statBonus;

public:

	virtual ~IEquipable() = default;

	// 장비 장착 해제
	virtual void Equip(Character* target) = 0;
	virtual void Unequip(Character* target) = 0;

	virtual EquipmentSlot GetSlot() const = 0;
	virtual int GetStatBonus() const = 0;

	bool IsEquipable() const override { return true; }

};