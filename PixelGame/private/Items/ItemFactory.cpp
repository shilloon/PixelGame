#include "../public/Items/ItemFactory.h"
#include "../public/Items/HealingItem.h"
#include "../public/Items/Weapon.h"
#include "../public/Items/Armor.h"
#include <iostream>

std::shared_ptr<IItem> ItemFactory::CreateItem(const std::string& itemName)
{

	// 회복 아이템
	if (itemName == "Monster Candy") {

		return std::make_shared<HealingItem>(
			"Monster Candy",
			"Has a distinct, non-licorice flavor.",
			10,
			5
		);

	}

	else if (itemName == "Butterscotch Pie") {

		return std::make_shared<HealingItem>(
			"Butterscotch Pie",
			"Full HP restored.",
			9999,
			50
		);

	}

	else if (itemName == "Spider Donut") {

		return std::make_shared<HealingItem>(
			"Spider Donut",
			"A donut made with Spider cider in the batter.",
			12,
			7
		);

	}

	else if (itemName == "Cinnamon Bun") {

		return std::make_shared<HealingItem>(
			"Cinnamon Bun",
			"Heals some HP. A psychedelic spin on an old classic",
			22,
			15
		);

	}

	// 무기
	else if (itemName == "Stick") {

		return std::make_shared<Weapon>(
			"Stick",
			"Its bark is worse than its bite.",
			0,
			10
		);

	}

	else if (itemName == "Toy Knife") {

		return std::make_shared<Weapon>(
			"Toy Knife",
			"Made of plastic. a rarity nowadays.",
			3,
			30
		);

	}

	else if (itemName == "Tough Glove") {

		return std::make_shared<Weapon>(
			"Tough Glove",
			"A worn pink leather glove. For five-fingered folk.",
			5,
			50
		);

	}

	// 방어구
	else if (itemName == "Bandage") {

		return std::make_shared<Armor>(
			"Bandage",
			"It has already been used several times.",
			0,
			10
		);

	}

	else if (itemName == "Faded Ribbon") {

		return std::make_shared<Armor>(
			"Faded Ribbon",
			"If you're cuter, monsters won't hit you as hard",
			3,
			30
		);

	}

	else if (itemName == "Manly Bandanna") {

		return std::make_shared<Armor>(
			"Manly Bandanna",
			"It has seen some wear. It has abs drawn on it.",
			7,
			50
		);

	}

	else {

		std::cout << "UnKnown Item: " << itemName << std::endl;
		return nullptr;

	}

}