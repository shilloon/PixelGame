#pragma once

#include "IGameState.h"
#include "../Entities/Player.h"
#include "../Items/IItem.h"
#include "../Items/ItemFactory.h"
#include "../Battle/UI/Button.h"
#include "../Map/Map.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

enum class ShopMode {

	MainMenu, // BUY/SELL/TALK/EXIT
	Buying, // 구매 모드
	Selling // 판매 모드

};

class ShopState : public IGameState {

private:

	std::shared_ptr<Player> player;
	ShopData* shopData;

	// 현재 모드
	ShopMode currentMode;
	int selectedItemIndex;
	int scrollOffset;
	int maxVisibleItems;

	// UI 요소
	sf::Font font;
	sf::RectangleShape background;
	sf::RectangleShape dialogBox;
	sf::RectangleShape itemListBox;
	sf::RectangleShape infoBox;

	// 텍스트
	sf::Text shopKeeperText;
	sf::Text dialogText;
	sf::Text goldText;
	sf::Text itemDescriptionText;
	sf::Text instructionText;

	// 아이템 리스트
	std::vector<sf::RectangleShape> itemSlots;
	std::vector<sf::Text> itemTexts;
	std::vector<sf::Text> itemPriceTexts;

	// 버튼
	std::unique_ptr<Button> buyButton;
	std::unique_ptr<Button> sellButton;
	std::unique_ptr<Button> talkButton;
	std::unique_ptr<Button> exitButton;
	std::unique_ptr<Button> confirmButton;
	std::unique_ptr<Button> backButton;

	// 마우스
	sf::Vector2i mousePos;

	// 구매/판매 아이템 리스트
	std::vector<std::shared_ptr<IItem>> currentItemList;

	// 헬퍼 함수
	void InitializeUI();
	void SetMode(ShopMode mode);
	void UpdateItemList();
	void UpdateDialog(const std::string& message);
	void BuySelectedItem();
	void SellSelectedItem();
	void ShowTalkDialog();

public:

	ShopState(std::shared_ptr<Player> playerPtr, ShopData* shop);
	~ShopState() override = default;

	void Enter() override;
	void Exit() override;
	void HandleInput(const sf::Event& event) override;
	void Update(float deltaTime) override;
	void Render(sf::RenderWindow& window) override;

};