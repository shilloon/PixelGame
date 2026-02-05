#include "../public/States/ShopState.h"
#include "../public/Utils/Constants.h"
#include <iostream>
#include <sstream>

ShopState::ShopState(std::shared_ptr<Player> playerPtr, ShopData* shop)
	: player(playerPtr), 
	shopData(shop),
	currentMode(ShopMode::MainMenu),
	selectedItemIndex(0),
	scrollOffset(0),
	maxVisibleItems(6)
{}

void ShopState::Enter()
{

	std::cout << "\n=== Entering Shop: " << shopData->shopName << " ===" << std::endl;

	InitializeUI();
	SetMode(ShopMode::MainMenu);

}

void ShopState::Exit()
{

	std::cout << "=== Exiting Shop ===" << std::endl;

}

void ShopState::HandleInput(const sf::Event& event)
{

	if (event.type == sf::Event::MouseMoved) {

		mousePos = sf::Vector2i(event.mouseMove.x, event.mouseMove.y);

	}

	if (event.type == sf::Event::MouseButtonPressed) {

		if (event.mouseButton.button == sf::Mouse::Left) {

			if (currentMode == ShopMode::MainMenu) {

				// 메인 메뉴 버튼
				if (buyButton && buyButton->IsHovered()) {

					buyButton->HandleClick(mousePos);

				}
				else if (sellButton && sellButton->IsHovered()) {

					sellButton->HandleClick(mousePos);

				}
				else if (talkButton && talkButton->IsHovered()) {

					talkButton->HandleClick(mousePos);

				}
				else if (exitButton && exitButton->IsHovered()) {

					exitButton->HandleClick(mousePos);

				}

			}
			else {

				// 구매/판매 모드 버튼
				if (confirmButton && confirmButton->IsHovered()) {

					confirmButton->HandleClick(mousePos);

				}
				else if (backButton && backButton->IsHovered()) {

					backButton->HandleClick(mousePos);

				}

			}

		}

	}

	if (event.type == sf::Event::MouseButtonReleased) {

		if (event.mouseButton.button == sf::Mouse::Left) {

			if (currentMode == ShopMode::MainMenu) {

				if (buyButton && buyButton->IsHovered()) {

					buyButton->HandleRelease();
					SetMode(ShopMode::Buying);

				}
				else if (sellButton && sellButton->IsHovered()) {

					sellButton->HandleRelease();
					SetMode(ShopMode::Selling);

				}
				else if (talkButton && talkButton->IsHovered()) {

					talkButton->HandleRelease();
					ShowTalkDialog();

				}
				else if (exitButton && exitButton->IsHovered()) {

					exitButton->HandleRelease();
					UpdateDialog(shopData->exitMessage);
					std::cout << "Exiting shop..." << std::endl;
					shouldExit = true;

				}
				else {

					if (buyButton) buyButton->HandleRelease();
					if (sellButton) sellButton->HandleRelease();
					if (talkButton) talkButton->HandleRelease();
					if (exitButton) exitButton->HandleRelease();

				}

			}
			else {

				if (confirmButton && confirmButton->IsHovered()) {

					confirmButton->HandleRelease();

					if (currentMode == ShopMode::Buying) {

						BuySelectedItem();

					}
					else if (currentMode == ShopMode::Selling) {

						SellSelectedItem();

					}

				}
				else if (backButton && backButton->IsHovered()) {

					backButton->HandleRelease();
					SetMode(ShopMode::MainMenu);

				}
				else {

					if (confirmButton) confirmButton->HandleRelease();
					if (backButton) backButton->HandleRelease();

				}

			}

		}

	}

	if (event.type == sf::Event::KeyPressed) {

		if (event.key.code == sf::Keyboard::Escape) {

			if (currentMode == ShopMode::MainMenu) {

				std::cout << "ESC pressed - Exiting shop..." << std::endl;
				UpdateDialog(shopData->exitMessage);
				shouldExit = true;

			}
			else {

				SetMode(ShopMode::MainMenu);

			}

		}
		
		// 구매/판매 모드 아이템 선택
		if (currentMode == ShopMode::Buying || currentMode == ShopMode::Selling) {

			if (currentItemList.empty()) return;

			if (event.key.code == sf::Keyboard::Up) {

				selectedItemIndex--;
				if (selectedItemIndex < 0) {

					selectedItemIndex = static_cast<int>(currentItemList.size()) - 1;

				}

				// 스크롤
				if (selectedItemIndex < scrollOffset) {

					scrollOffset = selectedItemIndex;

				}
				else if (selectedItemIndex >= scrollOffset + maxVisibleItems) {

					scrollOffset = selectedItemIndex - maxVisibleItems + 1;

				}

				UpdateItemList();

			}
			else if (event.key.code == sf::Keyboard::Down) {

				selectedItemIndex++;
				if (selectedItemIndex >= static_cast<int>(currentItemList.size())) {

					selectedItemIndex = 0;

				}

				if (selectedItemIndex < scrollOffset) {

					scrollOffset = 0;

				}
				else if (selectedItemIndex >= scrollOffset + maxVisibleItems) {

					scrollOffset = selectedItemIndex - maxVisibleItems + 1;

				}

				UpdateItemList();

			}

			else if (event.key.code == sf::Keyboard::Z || event.key.code == sf::Keyboard::Enter) {

				if (currentMode == ShopMode::Buying) {

					BuySelectedItem();

				}
				else if (currentMode == ShopMode::Selling) {

					SellSelectedItem();

				}

			}

		}

	}

}

void ShopState::Update(float deltaTime)
{

	if (currentMode == ShopMode::MainMenu) {

		if (buyButton) buyButton->Update(mousePos);
		if (sellButton) sellButton->Update(mousePos);
		if (talkButton) talkButton->Update(mousePos);
		if (exitButton) exitButton->Update(mousePos);

	}
	else {

		if (confirmButton) confirmButton->Update(mousePos);
		if (backButton) backButton->Update(mousePos);

	}

}

void ShopState::Render(sf::RenderWindow& window)
{

	// 배경
	window.draw(background);

	// 박스
	window.draw(dialogBox);
	window.draw(itemListBox);
	window.draw(infoBox);

	// 텍스트
	window.draw(shopKeeperText);
	window.draw(dialogText);
	window.draw(goldText);
	window.draw(instructionText);

	// 구매/판매 모드에서만 아이템 리스트 표시
	if (currentMode != ShopMode::MainMenu) {

		for (size_t i = 0; i < itemSlots.size(); i++) {

			window.draw(itemSlots[i]);
			window.draw(itemTexts[i]);
			window.draw(itemPriceTexts[i]);

		}

		window.draw(itemDescriptionText);

		// 확인/뒤로가기
		if (confirmButton) confirmButton->Render(window);
		if (backButton) backButton->Render(window);

	}
	else {

		if (buyButton) buyButton->Render(window);
		if (sellButton) sellButton->Render(window);
		if (talkButton) talkButton->Render(window);
		if (exitButton) exitButton->Render(window);

	}

}

void ShopState::InitializeUI()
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
	background.setFillColor(sf::Color(0, 0, 0, 220));

	// 대화 박스
	dialogBox.setSize(sf::Vector2f(700.0f, 150.0f));
	dialogBox.setPosition(50.0f, 50.0f);
	dialogBox.setFillColor(sf::Color(20, 20, 40, 250));
	dialogBox.setOutlineThickness(3.0f);
	dialogBox.setOutlineColor(sf::Color::White);

	// 아이템 리스트 박스
	itemListBox.setSize(sf::Vector2f(400.0f, 350.0f));
	itemListBox.setPosition(50.0f, 220.0f);
	itemListBox.setFillColor(sf::Color(20, 20, 40, 250));
	itemListBox.setOutlineThickness(3.0f);
	itemListBox.setOutlineColor(sf::Color::White);

	// 정보 박스
	infoBox.setSize(sf::Vector2f(280.0f, 350.0f));
	infoBox.setPosition(470.0f, 220.0f);
	infoBox.setFillColor(sf::Color(20, 20, 40, 250));
	infoBox.setOutlineThickness(3.0f);
	infoBox.setOutlineColor(sf::Color::White);

	// 상점 주인 이름
	shopKeeperText.setFont(font);
	shopKeeperText.setString(shopData->shopKeeper);
	shopKeeperText.setCharacterSize(28);
	shopKeeperText.setFillColor(sf::Color::Yellow);
	shopKeeperText.setStyle(sf::Text::Bold);
	shopKeeperText.setPosition(70.0f, 60.0f);

	// 대화 텍스트
	dialogText.setFont(font);
	dialogText.setCharacterSize(20);
	dialogText.setFillColor(sf::Color::White);
	dialogText.setPosition(70.0f, 150.0f);

	// 골드 표시
	goldText.setFont(font);
	goldText.setCharacterSize(22);
	goldText.setFillColor(sf::Color(255, 215, 0));
	goldText.setStyle(sf::Text::Bold);
	goldText.setPosition(490.0f, 240.0f);

	// 아이템 설명
	itemDescriptionText.setFont(font);
	itemDescriptionText.setCharacterSize(16);
	itemDescriptionText.setFillColor(sf::Color::White);
	itemDescriptionText.setPosition(490.0f, 290.0f);

	// 안내 텍스트
	instructionText.setFont(font);
	instructionText.setCharacterSize(16);
	instructionText.setFillColor(sf::Color(200, 200, 200));
	instructionText.setPosition(50.0f, 580.0f);

	// 메인 메뉴 버튼
	buyButton = std::make_unique<Button>(
		sf::Vector2f(485.0f, 370.0f),
		sf::Vector2f(250.0f, 35.0f),
		"BUY",
		&font
	);
	buyButton->SetColors(
		sf::Color(100, 200, 100),
		sf::Color(120, 220, 120),
		sf::Color(80, 180, 80),
		sf::Color(100, 200, 100)
	);
	buyButton->SetTextColor(sf::Color::White);

	sellButton = std::make_unique<Button>(
		sf::Vector2f(485.0f, 415.0f),
		sf::Vector2f(250.0f, 35.0f),
		"SELL",
		&font
	);
	sellButton->SetColors(
		sf::Color(200, 150, 100),
		sf::Color(220, 170, 120),
		sf::Color(180, 130, 80),
		sf::Color(200, 150, 100)
	);
	sellButton->SetTextColor(sf::Color::White);

	talkButton = std::make_unique<Button>(
		sf::Vector2f(485.0f, 460.0f),
		sf::Vector2f(250.0f, 35.0f),
		"TALK",
		&font
	);
	talkButton->SetColors(
		sf::Color(100, 150, 200),
		sf::Color(120, 170, 220),
		sf::Color(80, 130, 180),
		sf::Color(100, 150, 200)
	);
	talkButton->SetTextColor(sf::Color::White);

	exitButton = std::make_unique<Button>(
		sf::Vector2f(485.0f, 505.0f),
		sf::Vector2f(250.0f, 35.0f),
		"EXIT",
		&font
	);
	exitButton->SetColors(
		sf::Color(150, 150, 150),
		sf::Color(170, 170, 170),
		sf::Color(130, 130, 130),
		sf::Color(150, 150, 150)
	);
	exitButton->SetTextColor(sf::Color::White);

	// 구매/판매 확인 버튼
	confirmButton = std::make_unique<Button>(
		sf::Vector2f(485.0f, 460.0f),
		sf::Vector2f(250.0f, 35.0f),
		"CONFIRM",
		&font
	);
	confirmButton->SetColors(
		sf::Color(100, 200, 100),
		sf::Color(120, 220, 120),
		sf::Color(80, 180, 80),
		sf::Color(100, 200, 100)
	);
	confirmButton->SetTextColor(sf::Color::White);

	backButton = std::make_unique<Button>(
		sf::Vector2f(485.0f, 505.0f),
		sf::Vector2f(250.0f, 35.0f),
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

	// 아이템 슬롯 생성
	itemSlots.clear();
	itemTexts.clear();
	itemPriceTexts.clear();

	for (int i = 0; i < 6; i++) {

		sf::RectangleShape slot;
		slot.setSize(sf::Vector2f(370.0f, 50.0f));
		slot.setPosition(65.0f, 235.0f + i * 55.0f);
		slot.setFillColor(sf::Color(40, 40, 60, 200));
		slot.setOutlineThickness(2.0f);
		slot.setOutlineColor(sf::Color(100, 100, 120));
		itemSlots.push_back(slot);

		sf::Text text;
		text.setFont(font);
		text.setCharacterSize(18);
		text.setFillColor(sf::Color::White);
		text.setPosition(75.0f, 243.0f + i * 55.0f);
		itemTexts.push_back(text);

		sf::Text priceText;
		priceText.setFont(font);
		priceText.setCharacterSize(18);
		priceText.setFillColor(sf::Color(255, 215, 0));
		priceText.setPosition(350.0f, 243.0f + i * 55.0f);
		itemPriceTexts.push_back(priceText);

	}

}

void ShopState::SetMode(ShopMode mode)
{

	currentMode = mode;
	selectedItemIndex = 0;
	scrollOffset = 0;
	currentItemList.clear();

	switch (mode) {

	case ShopMode::MainMenu:
		UpdateDialog(shopData->welcomeMessage);
		instructionText.setString("Select an option with mouse or Esc to exit");
		break;

	case ShopMode::Buying:
		UpdateDialog("What would you like to buy?");
		instructionText.setString("Arrow Keys: Select | Z/Enter: Buy | X/ESC: Back");

		// 판매 아이템 리스트
		for (const auto& itemName : shopData->itemForSale) {

			auto item = ItemFactory::CreateItem(itemName);
			if (item) {

				currentItemList.push_back(item);

			}

		}

		break;

	case ShopMode::Selling:
		UpdateDialog("What would you like to sell?");
		instructionText.setString("Arrow keys: Select | Z/Enter: Sell | X/ESC: Back");

		// 플레이어 인벤토리 -> 판매 리스트로
		currentItemList = player->GetInventory();
		break;

	}

	UpdateItemList();

}

void ShopState::UpdateItemList()
{

	std::stringstream ss;
	ss << "Gold: " << player->GetGold() << "G";
	goldText.setString(ss.str());

	// 아이템 슬롯 업데이트
	for (size_t i = 0; i < itemSlots.size(); i++) {

		size_t itemIndex = scrollOffset + i;

		if (itemIndex < currentItemList.size()) {

			auto item = currentItemList[itemIndex];

			// 아이템 이름
			itemTexts[i].setString(item->GetName());
			itemTexts[i].setFillColor(sf::Color::White);

			// 가격 표시
			if (currentMode == ShopMode::Buying) {

				itemPriceTexts[i].setString(std::to_string(item->GetPrice()) + "G");

			}
			else if (currentMode == ShopMode::Selling) {

				itemPriceTexts[i].setString(std::to_string(item->GetSellPrice()) + "G");

			}

			else {

				itemPriceTexts[i].setString("");

			}

			// 선택된 아이템 하이라이트 적용
			if (static_cast<int>(itemIndex) == selectedItemIndex) {

				itemSlots[i].setOutlineColor(sf::Color::Yellow);
				itemSlots[i].setOutlineThickness(3.0f);
				itemTexts[i].setFillColor(sf::Color::Yellow);

				// 아이템 설명 업데이트
				std::stringstream desc;
				desc << item->GetName() << "\n\n";
				
				// 설명 줄바꿈
				std::string description = item->GetDescription();
				std::string line = "";
				std::istringstream words(description);
				std::string word;

				while (words >> word) {

					if (line.length() + word.length() + 1 > 25) {

						desc << line << "\n";
						line = word;

					}
					else {

						if (!line.empty()) line += " ";
						line += word;

					}

				}

				if (!line.empty()) {

					desc << line << "\n";

				}

				desc << "\n";

				if (currentMode == ShopMode::Buying) {

					desc << "Price: " << item->GetPrice() << "G";

				}
				else {

					desc << "Sell: " << item->GetSellPrice() << "G";

				}

				itemDescriptionText.setString(desc.str());

			}

			else {

				itemSlots[i].setOutlineColor(sf::Color(100, 100, 120));
				itemSlots[i].setOutlineThickness(2.0f);

			}

		}
		else {

			itemTexts[i].setString("");
			itemPriceTexts[i].setString("");
			itemSlots[i].setOutlineColor(sf::Color(100, 100, 120));
			itemSlots[i].setOutlineThickness(2.0f);
			
		}

	}

	// 아이템이 없을 시
	if (currentItemList.empty()) {

		if (currentMode == ShopMode::Selling) {

			itemDescriptionText.setString("Your inventory is empty.\nNothing to sell.");

		}
		else {

			itemDescriptionText.setString("No items available.");

		}

	}

}

void ShopState::UpdateDialog(const std::string& message)
{

	dialogText.setString(message);

}

void ShopState::BuySelectedItem()
{

	if (currentItemList.empty() || selectedItemIndex >= static_cast<int>(currentItemList.size())) {

		return;

	}

	auto item = currentItemList[selectedItemIndex];
	int price = item->GetPrice();

	// 골드 확인
	if (player->GetGold() < price) {

		std::cout << "Not enough gold!" << std::endl;
		UpdateDialog("You don't have enough gold!");
		return;

	}

	// 인벤토리 Full 상태 확인
	if (player->IsInventoryFull()) {

		std::cout << "Inventory is full!" << std::endl;
		UpdateDialog("Your inventory is full!");
		return;

	}

	// 구매 성공
	player->AddGold(-price); // 골드 차감

	// 새 아이템 생성 후 추가
	auto newItem = ItemFactory::CreateItem(item->GetName());
	if (newItem) {

		player->AddItem(newItem);

		std::cout << "Bought " << item->GetName() << " for " << price << "G!" << std::endl;
		UpdateDialog(shopData->buyMessage);
		UpdateItemList();

	}

}

void ShopState::SellSelectedItem()
{

	if (currentItemList.empty() || selectedItemIndex >= static_cast<int>(currentItemList.size())) {

		return;

	}

	auto item = currentItemList[selectedItemIndex];

	// 중요 아이템은 판매 불가
	if (item->IsImportant()) {

		std::cout << "Cannot sell important item!" << std::endl;
		UpdateDialog("You can't sell that!");
		return;

	}

	int sellPrice = item->GetSellPrice();

	// 판매 성공
	player->AddGold(sellPrice);
	player->RemoveItem(item);

	std::cout << "Sold " << item->GetName() << " for " << sellPrice << "G!" << std::endl;
	UpdateDialog(shopData->sellMessage);

	// 인덱스 조정
	if (selectedItemIndex >= static_cast<int>(player->GetInventory().size())) {

		selectedItemIndex = static_cast<int>(player->GetInventory().size()) - 1;
		if (selectedItemIndex < 0) selectedItemIndex = 0;

	}

	// 리스트 갱신
	currentItemList = player->GetInventory();
	UpdateItemList();

}

void ShopState::ShowTalkDialog()
{

	// 랜덤 대화
	std::vector<std::string> dialogues = {
		"Business is good today!",
		"These are the finest items!",
		"Come back anytime!",
		"I've got the best deals!",
		"Quality goods at pair prices!"
	};

	int randomIndex = rand() % dialogues.size();
	UpdateDialog(dialogues[randomIndex]);

	std::cout << shopData->shopKeeper << ": " << dialogues[randomIndex] << std::endl;

}
