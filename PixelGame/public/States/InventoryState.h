#pragma once

#include "IGameState.h"
#include "../Entities/Player.h"
#include "../Items/IItem.h"
#include "../Items/IUsable.h"
#include "../Items/IEquipable.h"
#include "../Battle/UI/Button.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class InventoryState : public IGameState {

private:

	std::shared_ptr<Player> player;

	// UI 요소
	sf::Font font;
	sf::Text titleText;
	sf::Text instructionText;
	sf::Text itemDescriptionText;

	// 아이템 리스트
	std::vector<sf::RectangleShape> itemSlots;
	std::vector<sf::Text> itemTexts;
	int selectedItemIndex;
	int maxVisibleItems;

	// 버튼
	std::unique_ptr<Button> useButton;
	std::unique_ptr<Button> equipButton;
	std::unique_ptr<Button> dropButton;
	std::unique_ptr<Button> infoButton;
	std::unique_ptr<Button> backButton;

	// 배경
	sf::RectangleShape background;
	sf::RectangleShape itemListBackground;
	sf::RectangleShape descriptionBackground;
	
	// 마우스
	sf::Vector2i mousePos;

	// 헬퍼 함수
	void InitializeUI();
	void UpdateItemList();
	void UpdateSelectedItemInfo();
	void UseSelectedItem();
	void EquipSelectedItem();
	void DropSelectedItem();
	void ShowItemInfo();

public:

	InventoryState(std::shared_ptr<Player> playerPtr);
	~InventoryState() override = default;

	void Enter() override;
	void Exit() override;
	void HandleInput(const sf::Event& event) override;
	void Update(float deltaTime) override;
	void Render(sf::RenderWindow& window) override;

};