#pragma once

#include "IUsable.h"
#include "../Entities/Character.h"
#include <iostream>

/*
*  회복 아이템
*/
class HealingItem : public IUsable {

private:

	int healAmount;

public:

	HealingItem(const std::string& itemName, const std::string& desc, int heal, int buyPrice, int sellValue = -1)
		:	healAmount(heal)
	{
	
		name = itemName;
		description = desc;
		price = buyPrice;
		sellPrice = (sellValue < 0) ? buyPrice / 2 : sellValue;
		important = false;
	
	}

	void Use(Character* target) override 
	{

		if (!target || !target->IsAlive()) {

			std::cout << "Cannot use " << name << "!" << std::endl;
			return;

		}

		std::cout << "\nUsed " << name << "!" << std::endl;
		target->Heal(healAmount);
		std::cout << description << std::endl;

	}

	const char* GetName() const override { return name.c_str(); }
	const char* GetDescription() const override { return description.c_str(); }
	int GetPrice() const override { return price; }
	int GetSellPrice() const override { return sellPrice; }
	bool IsImportant() const override { return important; }

	int GetHealAmount() const { return healAmount; }

};