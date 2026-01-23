#pragma once

#include "Character.h"
#include <SFML/Graphics.hpp>

// LSP - Player는 Character를 상속 받음
class Player : public Character {

private:

	// 이동 관련
	float moveSpeed;
	sf::Vector2f velocity;

	// 경제 시스템
	int gold;

	// TODO : 장비 슬롯

	// 방향
	enum class Direction {
		Up,
		Down,
		Left,
		Right
	};
	Direction facing;

	// 비주얼 (임시)
	sf::RectangleShape visualShape; 
	void UpdateVisual();

public:

	Player();
	Player(const std::string& name, const sf::Vector2f& startPos);
	~Player() override = default;

	// Entity 인터페이스 구현
	void Update(float deltaTime) override;
	void Render(sf::RenderWindow& window) override;

	// 이동 관련
	void Move(const sf::Vector2f& direction, float deltaTime);
	void SetVelocity(const sf::Vector2f& vel) { velocity = vel; }
	sf::Vector2f GetVelocity() const { return velocity; }

	// 입력 처리
	void HandleMovementInput();

	// 골드 관련
	void AddGold(int amount);
	bool SpendGold(int amount);
	int GetGold() const { return gold; }

	// TODO : 장비 관련

	// 플레이어 특화 전투
	void TakeDamage(int damage) override;
	void Die() override;

	// TODO : 세이브 / 로드

	// 방향 관련
	void SetFacingDirection(Direction dir) { facing = dir; }

	// 충돌 체크용
	sf::FloatRect GetCollisionBounds() const;

};