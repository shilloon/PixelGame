#pragma once

#include "IEquipable.h"
#include "../Entities/Character.h"
#include <iostream>

/*
*  방어구 아이템
*/
class Armor : public IEquipable {

public:

	Armor(const std::string& itemName, const std::string& desc, int defenseBonus, int buyPrice, int sellValue = -1)
	{

		name = itemName;
		description = desc;
		statBonus = defenseBonus;
		price = buyPrice;
		sellPrice = (sellValue < 0) ? buyPrice / 2 : sellValue;
		slot = EquipmentSlot::Armor;
		important = false;

	}

	void Equip(Character* target) override
	{

		if (!target) return;

		std::cout << "\nEquipped " << name << "!" << std::endl;
		std::cout << "Defense +" << statBonus << std::endl;
		target->SetDefense(target->GetDefense() + statBonus);

	}

	void Unequip(Character* target) override
	{

		if (!target) return;

		std::cout << "\nUnequipped " << name << "!" << std::endl;
		target->SetDefense(target->GetDefense() - statBonus);

	}

	const char* GetName() const override { return name.c_str(); }
	const char* GetDescription() const override { return description.c_str(); }
	int GetPrice() const override { return price; }
	int GetSellPrice() const override { return sellPrice; }
	bool IsImportant() const override { return important; }

	EquipmentSlot GetSlot() const override { return slot; }
	int GetStatBonus() const override { return statBonus; }

};