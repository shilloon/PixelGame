#pragma once

#include "IEquipable.h"
#include "../Entities/Character.h"
#include <iostream>

/*
*  무기 아이템
*/

class Weapon : public IEquipable {

public:

	Weapon(const std::string& itemName, const std::string& desc, int attackBonus, int buyPrice, int sellValue = -1)
	{

		name = itemName;
		description = desc;
		statBonus = attackBonus;
		price = buyPrice;
		sellPrice = (sellValue < 0) ? buyPrice / 2 : sellValue;
		slot = EquipmentSlot::Weapon;
		important = false;

	}

	void Equip(Character* target) override
	{

		if (!target) return;
	

		std::cout << "\nEquipped " << name << "!" << std::endl;
		std::cout << "Attack +" << statBonus << std::endl;
		target->SetAttack(target->GetAttack() + statBonus);

	}

	void Unequip(Character* target) override
	{

		if (!target) return;

		std::cout << "\nUnequipped " << name << "!" << std::endl;
		target->SetAttack(target->GetAttack() - statBonus);

	}

	const char* GetName() const override { return name.c_str(); }
	const char* GetDescription() const override { return description.c_str(); }
	int GetPrice() const override { return price; }
	int GetSellPrice() const override { return sellPrice; }
	bool IsImportant() const override { return important; }

	EquipmentSlot GetSlot() const override { return slot; }
	int GetStatBonus() const override { return statBonus; }

};