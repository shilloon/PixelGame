#include "../public/States/InventoryState.h"
#include "../public/Utils/Constants.h"
#include <iostream>
#include <sstream>
#include <string>

InventoryState::InventoryState(std::shared_ptr<Player> playerPtr)
	: player(playerPtr), selectedItemIndex(0), maxVisibleItems(8)
{
}

void InventoryState::Enter()
{

	std::cout << "\n=== Entering Inventory ===" << std::endl;

	InitializeUI();
	UpdateItemList();
	UpdateSelectedItemInfo();

}

void InventoryState::Exit()
{

	std::cout << "=== Exiting Inventory ===" << std::endl;

}

void InventoryState::HandleInput(const sf::Event& event)
{

	auto& inventory = player->GetInventory();

	if (event.type == sf::Event::MouseMoved) {

		mousePos = sf::Vector2i(event.mouseMove.x, event.mouseMove.y);

	}

	if (event.type == sf::Event::MouseButtonPressed) {

		if (event.mouseButton.button == sf::Mouse::Left) {

			if (useButton && useButton->IsHovered() && useButton->IsEnabled()) {

				useButton->HandleClick(mousePos);

			}
			else if (equipButton && equipButton->IsHovered() && equipButton->IsEnabled()) {

				equipButton->HandleClick(mousePos);

			}
			else if (dropButton && dropButton->IsHovered() && dropButton->IsEnabled()) {

				dropButton->HandleClick(mousePos);

			}
			else if (backButton && backButton->IsHovered()) {

				backButton->HandleClick(mousePos);

			}

		}

	}

	if (event.type == sf::Event::MouseButtonReleased) {

		if (event.mouseButton.button == sf::Mouse::Left) {

			bool actionPerformed = false;

			if (useButton && useButton->IsHovered() && useButton->IsEnabled()) {

				useButton->HandleRelease();
				UseSelectedItem();
				actionPerformed = true;

			}
			else if (equipButton && equipButton->IsHovered() && equipButton->IsEnabled()) {

				equipButton->HandleRelease();
				EquipSelectedItem();
				actionPerformed = true;

			}
			else if (dropButton && dropButton->IsHovered() && dropButton->IsEnabled()) {

				dropButton->HandleRelease();
				DropSelectedItem();
				actionPerformed = true;

			}
			else if (backButton && backButton->IsHovered()) {

				backButton->HandleRelease();
				shouldExit = true;
				actionPerformed = true;

			}

			if (!actionPerformed) {

				if (useButton) useButton->HandleRelease();
				if (equipButton) equipButton->HandleRelease();
				if (dropButton) dropButton->HandleRelease();
				if (backButton) backButton->HandleRelease();
			
			}

			if (useButton) useButton->Update(mousePos);
			if (equipButton) equipButton->Update(mousePos);
			if (dropButton) dropButton->Update(mousePos);
			if (backButton) backButton->Update(mousePos);

		}

	}

	if (event.type == sf::Event::KeyPressed) {

		if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::X) {

			shouldExit = true;

		}

		if (inventory.empty()) return;

		// 아이템 선택
		if (event.key.code == sf::Keyboard::Up) {

			selectedItemIndex--;
			if (selectedItemIndex < 0) {

				selectedItemIndex = static_cast<int>(inventory.size()) - 1;

			}

			UpdateItemList();
			UpdateSelectedItemInfo();

		}
		else if (event.key.code == sf::Keyboard::Down) {

			selectedItemIndex++;
			if (selectedItemIndex >= static_cast<int>(inventory.size())) {

				selectedItemIndex = 0;

			}

			UpdateItemList();
			UpdateSelectedItemInfo();

		}

		// Z or Enter로 사용/장착
		else if (event.key.code == sf::Keyboard::Z || event.key.code == sf::Keyboard::Enter) {

			auto selectedItem = inventory[selectedItemIndex];

			if (selectedItem->IsUsable()) {

				UseSelectedItem();

			}
			else if (selectedItem->IsEquipable()) {

				EquipSelectedItem();

			}

		}

	}

}

void InventoryState::Update(float deltaTime)
{

	if (useButton) useButton->Update(mousePos);
	if (equipButton) equipButton->Update(mousePos);
	if (dropButton) dropButton->Update(mousePos);
	if (backButton) backButton->Update(mousePos);

}

void InventoryState::Render(sf::RenderWindow& window)
{

	// 배경
	window.draw(background);

	// 아이템 리스트 박스
	window.draw(itemListBackground);

	// 설명 박스
	window.draw(descriptionBackground);

	// 타이틀
	window.draw(titleText);

	// 아이템 슬롯과 텍스트
	for (size_t i = 0; i < itemSlots.size(); i++) {

		window.draw(itemSlots[i]);
		window.draw(itemTexts[i]);

	}

	// 아이템 설명
	window.draw(itemDescriptionText);

	// 버튼들
	if (useButton) {

		useButton->Render(window);

		static bool debugPrinted = false;
		if (!debugPrinted) {

			std::cout << "USE button text: '" << useButton->GetText() << "'" << std::endl;
			std::cout << "USE button text color: "
				<< (int)useButton->GetTextColor().r << ", "
				<< (int)useButton->GetTextColor().g << ", "
				<< (int)useButton->GetTextColor().b << ", "
				<< (int)useButton->GetTextColor().a << std::endl;
			debugPrinted = true;
		
		}

	}
	if (equipButton) equipButton->Render(window);
	if (dropButton) dropButton->Render(window);
	if (backButton) backButton->Render(window);

	// 안내 텍스트
	window.draw(instructionText);

}

void InventoryState::InitializeUI()
{

	// 폰트 로드
	std::vector<std::string> fontPaths = {
		"C:/Windows/Fonts/arial.ttf",
		"C:/Windows/Fonts/malgun.ttf",
		"C:/Windows/Fonts/gulim.ttf",
		"arial.ttf"
	};

	bool fontLoaded = false;
	for (const auto& path : fontPaths) {

		if (font.loadFromFile(path)) {

			std::cout << "Font loaded: " << path << std::endl;
			fontLoaded = true;
			break;

		}

	}

	if (!fontLoaded) {

		std::cout << "Warning: Could not load font!" << std::endl;
		return;

	}

	// 배경
	background.setSize(sf::Vector2f(
		static_cast<float>(Constants::WINDOW_WIDTH),
		static_cast<float>(Constants::WINDOW_HEIGHT)
	));
	background.setFillColor(sf::Color(0, 0, 0, 200));

	// 아이템 리스트 배경
	itemListBackground.setSize(sf::Vector2f(450.0f, 450.0f));
	itemListBackground.setPosition(50.0f, 112.0f);
	itemListBackground.setFillColor(sf::Color(20, 20, 40, 250));
	itemListBackground.setOutlineThickness(3.0f);
	itemListBackground.setOutlineColor(sf::Color::White);

	// 설명 배경
	descriptionBackground.setSize(sf::Vector2f(250.0f, 450.0f));
	descriptionBackground.setPosition(520.0f, 100.0f);
	descriptionBackground.setFillColor(sf::Color(20, 20, 40, 250));
	descriptionBackground.setOutlineThickness(3.0f);
	descriptionBackground.setOutlineColor(sf::Color::White);

	// 타이틀
	titleText.setFont(font);
	titleText.setString("INVENTORY");
	titleText.setCharacterSize(36);
	titleText.setFillColor(sf::Color::Yellow);
	titleText.setStyle(sf::Text::Bold);
	titleText.setPosition(60.0f, 50.0f);

	// 안내 텍스트
	instructionText.setFont(font);
	instructionText.setString(
		"Arrow Keys: Select | Z/Enter: Use\n"
		"X/ESC: Back"
	);
	instructionText.setCharacterSize(16);
	instructionText.setFillColor(sf::Color(200, 200, 200));
	instructionText.setPosition(50.0f, 565.0f);

	// 아이템 설명
	itemDescriptionText.setFont(font);
	itemDescriptionText.setCharacterSize(16);
	itemDescriptionText.setFillColor(sf::Color::White);
	itemDescriptionText.setPosition(535.0f, 115.0f);

	// 아이템 슬롯 변경
	itemSlots.clear();
	itemTexts.clear();

	for (int i = 0; i < maxVisibleItems; i++) {

		// 슬롯
		sf::RectangleShape slot;
		slot.setSize(sf::Vector2f(420.0f, 50.0f));
		slot.setPosition(65.0f, 120.0f + i * 55.0f);
		slot.setFillColor(sf::Color(40, 40, 60, 200));
		slot.setOutlineThickness(2.0f);
		slot.setOutlineColor(sf::Color(100, 100, 120));
		itemSlots.push_back(slot);

		// 텍스트
		sf::Text text;
		text.setFont(font);
		text.setCharacterSize(20);
		text.setFillColor(sf::Color::White);
		text.setPosition(75.0f, 128.0f + i * 55.0f);
		itemTexts.push_back(text);

	}

	// 버튼들
	useButton = std::make_unique<Button>(
		sf::Vector2f(535.0f, 360.0f),
		sf::Vector2f(220.0f, 35.0f),
		"USE",
		&font
	);

	useButton->SetColors(
		sf::Color(100, 200, 100),
		sf::Color(120, 220, 120),
		sf::Color(80, 180, 80),
		sf::Color(100, 200, 100)
	);
	useButton->SetTextColor(sf::Color::White);

	equipButton = std::make_unique<Button>(
		sf::Vector2f(535.0f, 405.0f),
		sf::Vector2f(220.0f, 35.0f),
		"EQUIP",
		&font
	);
	equipButton->SetColors(
		sf::Color(100, 150, 200),
		sf::Color(120, 170, 220),
		sf::Color(80, 130, 180),
		sf::Color(100, 150, 200)
	);
	equipButton->SetTextColor(sf::Color::White);

	dropButton = std::make_unique<Button>(
		sf::Vector2f(535.0f, 450.0f),
		sf::Vector2f(220.0f, 35.0f),
		"DROP",
		&font
	);
	dropButton->SetColors(
		sf::Color(200, 100, 100),
		sf::Color(220, 120, 120),
		sf::Color(180, 80, 80),
		sf::Color(200, 100, 100)
	);
	dropButton->SetTextColor(sf::Color::White);

	backButton = std::make_unique<Button>(
		sf::Vector2f(535.0f, 495.0f),
		sf::Vector2f(220.0f, 35.0f),
		"BACK",
		&font
	);
	backButton->SetColors(
		sf::Color(150, 150, 150),
		sf::Color(170, 170, 170),
		sf::Color(130, 130, 130),
		sf::Color(150, 150, 150)
	);
	backButton->SetTextColor(sf::Color::White);

}

void InventoryState::UpdateItemList()
{

	auto& inventory = player->GetInventory();

	for (size_t i = 0; i < itemSlots.size(); ++i) {

		if (i < inventory.size()) {

			auto item = inventory[i];

			// 아이템 이름
			std::string itemName = item->GetName();

			// 장착 표시
			if (item->IsEquipable()) {

				auto equip = std::dynamic_pointer_cast<IEquipable>(item);
				if (equip == player->GetEquippedWeapon() || equip == player->GetEquippedArmor()) {

					itemName = "* " + itemName;

				}

			}

			itemTexts[i].setString(itemName);
			itemTexts[i].setFillColor(sf::Color::White);

		}
		else {

			itemTexts[i].setString("");

		}

		// 선택된 아이템 하이라이트 적용
		if (static_cast<int>(i) == selectedItemIndex && i < inventory.size()) {

			itemSlots[i].setOutlineColor(sf::Color::Yellow);
			itemSlots[i].setOutlineThickness(3.0f);
			itemTexts[i].setFillColor(sf::Color::Yellow);

		}
		else {

			itemSlots[i].setOutlineColor(sf::Color(100, 100, 120));
			itemSlots[i].setOutlineThickness(2.0f);

		}
	}

}

void InventoryState::UpdateSelectedItemInfo()
{

	auto& inventory = player->GetInventory();

	if (inventory.empty()) {

		itemDescriptionText.setString("Inventory is empty.");

		if (useButton) {

			useButton->HandleRelease();
			useButton->SetEnabled(false);

		}

		if (equipButton) {

			equipButton->HandleRelease();
			equipButton->SetEnabled(false);

		}

		if (dropButton) {

			dropButton->HandleRelease();
			dropButton->SetEnabled(false);

		}

		return;

	}

	if (selectedItemIndex < 0 || selectedItemIndex >= static_cast<int>(inventory.size())) {

		selectedItemIndex = 0;

	}

	auto selectedItem = inventory[selectedItemIndex];

	// 설명 텍스트
	std::stringstream ss;
	ss << selectedItem->GetName() << "\n\n";

	std::string desc = selectedItem->GetDescription();
	std::string line = "";
	std::istringstream words(desc);
	std::string word;

	while (words >> word) {

		if (line.length() + word.length() + 1 > 25) {

			ss << line << "\n";
			line = word;

		}
		else {

			if (!line.empty()) line += " ";
			line += word;

		}

	}

	if (!line.empty()) {

		ss << line << "\n";

	}

	ss << "\n";
	ss << "Value: " << selectedItem->GetPrice() << "G\n";
	ss << "Sell: " << selectedItem->GetSellPrice() << "G";

	itemDescriptionText.setString(ss.str());

	// 버튼 비활성화/활성화
	bool isUsable = selectedItem->IsUsable();
	bool isEquipable = selectedItem->IsEquipable();
	bool canDrop = !selectedItem->IsImportant();

	if (useButton) {

		if (!isUsable && useButton->IsEnabled()) {

			useButton->HandleRelease();

		}

		useButton->SetEnabled(isUsable);

	}

	if (equipButton) {

		if (!isEquipable && equipButton->IsEnabled()) {

			equipButton->HandleRelease();

		}

		equipButton->SetEnabled(isEquipable);

	}

	if (dropButton) {

		if (!canDrop && dropButton->IsEnabled()) {

			dropButton->HandleRelease();

		}

		dropButton->SetEnabled(canDrop);

	}

}

void InventoryState::UseSelectedItem()
{

	auto& inventory = player->GetInventory();

	if (selectedItemIndex < 0 || selectedItemIndex >= static_cast<int>(inventory.size())) {

		return;

	}

	auto item = inventory[selectedItemIndex];
	if (player->UseItem(item)) {

		std::cout << "Used " << item->GetName() << "!" << std::endl;

		// 아이템이 제거되면 인덱스 조정
		if (selectedItemIndex >= static_cast<int>(inventory.size())) {

			selectedItemIndex = static_cast<int>(inventory.size()) - 1;

		}

		if (useButton) { useButton->HandleRelease(); }
		if (equipButton) { equipButton->HandleRelease(); }
		if (dropButton) { dropButton->HandleRelease(); }

		UpdateItemList();
		UpdateSelectedItemInfo();

		if (useButton) useButton->Update(mousePos);
		if (equipButton) equipButton->Update(mousePos);
		if (dropButton) dropButton->Update(mousePos);

	}

}

void InventoryState::EquipSelectedItem()
{

	auto& inventory = player->GetInventory();

	if (selectedItemIndex < 0 || selectedItemIndex >= static_cast<int>(inventory.size())) {

		return;

	}

	auto item = inventory[selectedItemIndex];
	if (item->IsEquipable()) {

		auto equipment = std::dynamic_pointer_cast<IEquipable>(item);
		if (equipment) {

			player->EquipItem(equipment);

			if (useButton) useButton->HandleRelease();
			if (equipButton) equipButton->HandleRelease();
			if (dropButton) dropButton->HandleRelease();

			UpdateItemList();
			UpdateSelectedItemInfo();

			if (useButton) useButton->Update(mousePos);
			if (equipButton) equipButton->Update(mousePos);
			if (dropButton) dropButton->Update(mousePos);

		}

	}

}

void InventoryState::DropSelectedItem()
{

	auto& inventory = player->GetInventory();

	if (selectedItemIndex < 0 || selectedItemIndex >= static_cast<int>(inventory.size())) {

		return;

	}

	auto item = inventory[selectedItemIndex];
	if(!item->IsImportant()){
	
		std::cout << "Dropped " << item->GetName() << "." << std::endl;
		player->RemoveItem(item);

		// 인덱스 조정
		if (selectedItemIndex >= static_cast<int>(inventory.size())) {

			selectedItemIndex = static_cast<int>(inventory.size()) - 1;

		}
	
		if (useButton) useButton->HandleRelease();
		if (equipButton) equipButton->HandleRelease();
		if (dropButton) dropButton->HandleRelease();

		UpdateItemList();
		UpdateSelectedItemInfo();

		if (useButton) useButton->Update(mousePos);
		if (equipButton) equipButton->Update(mousePos);
		if (dropButton) dropButton->Update(mousePos);

	}

}

void InventoryState::ShowItemInfo()
{
}
