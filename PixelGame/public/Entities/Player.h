#pragma once

#include "Character.h"
#include "../Items/IItem.h"
#include "../Items/IUsable.h"
#include "../Items/IEquipable.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

// LSP - Player는 Character를 상속 받음
class Player : public Character {

public:

	Player();
	Player(const std::string& name, const sf::Vector2f& startPos);
	~Player() override = default;
	
	// 방향
	enum class Direction {
		Up,
		Down,
		Left,
		Right
	};

	// Entity 인터페이스 구현
	void Update(float deltaTime) override;
	void Render(sf::RenderWindow& window) override;

	// 이동 관련
	void Move(const sf::Vector2f& direction, float deltaTime);
	void SetVelocity(const sf::Vector2f& vel) { velocity = vel; }
	sf::Vector2f GetVelocity() const { return velocity; }
	Direction GetFacingDirection() const { return facing; }

	// 입력 처리
	void HandleMovementInput();

	// 골드 관련
	void AddGold(int amount);
	bool SpendGold(int amount);
	int GetGold() const { return gold; }

	// 인벤토리 관련
	bool AddItem(std::shared_ptr<IItem> item);
	bool RemoveItem(std::shared_ptr<IItem> item);
	bool HasItem(const std::string& itemName) const;
	const std::vector<std::shared_ptr<IItem>>& GetInventory() const { return inventory; }
	int GetInventorySize() const { return inventory.size(); }
	int GetMaxInventorySize() const { return maxInventorySize; }
	bool IsInventoryFull() const { return inventory.size() >= maxInventorySize; }

	// 아이템 사용
	bool UseItem(std::shared_ptr<IItem> item);

	// 장비 관련
	bool EquipItem(std::shared_ptr<IEquipable> equipment);
	void UnequipWeapon();
	void UnequipArmor();
	std::shared_ptr<IEquipable> GetEquippedWeapon() const { return equippedWeapon; }
	std::shared_ptr<IEquipable> GetEquippedArmor() const { return equippedArmor; }

	// 플레이어 특화 전투
	void TakeDamage(int damage) override;
	void Die() override;

	// TODO : 세이브 / 로드

	// 방향 관련
	void SetFacingDirection(Direction dir) { facing = dir; }

	// 충돌 체크용
	sf::FloatRect GetCollisionBounds() const;

private:

	Direction facing;

	// 이동 관련
	float moveSpeed;
	sf::Vector2f velocity;

	// 경제 시스템
	int gold;

	// 인벤토리
	std::vector<std::shared_ptr<IItem>> inventory;
	int maxInventorySize;

	// 장비 슬롯
	std::shared_ptr<IEquipable> equippedWeapon;
	std::shared_ptr<IEquipable> equippedArmor;

	// 비주얼 (임시)
	sf::RectangleShape visualShape;
	void UpdateVisual();

};