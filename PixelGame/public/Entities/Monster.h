#pragma once

#include "Character.h"
#include <SFML/Graphics.hpp>
#include <functional>

// LSP : Monster는 Character를 상속받음
class Monster : public Character {

public:

	// 몬스터 행동 패턴
	enum class BehaviorType {
		Passive, // 비공격 상태
		Aggressive, // 선 공격
		Defensive // 방어적
	};

protected:

	// 보상
	int expReward;
	int goldReward;

	// AI 관련
	BehaviorType behavior;
	float attackCooldown;
	float currentCooldown;

	// 비주얼
	sf::RectangleShape visualShape;
	sf::Color baseColor;

	// 타겟
	Character* target;

	void UpdateVisual();

public:

	Monster();
	Monster(const std::string& name, const sf::Vector2f& pos, int hp, int attack, int defense, int level, int expReward, int goldReward, BehaviorType behavior = BehaviorType::Aggressive);
	virtual ~Monster() = default;

	// Entity 인터페이스 구현
	void Update(float deltaTime) override;
	void Render(sf::RenderWindow& window) override;

	// AI 행동
	virtual void PerformAI(float DeltaTime);
	virtual void AttackTarget();

	// 보상
	int GetExpReward() const { return expReward; }
	int GetGoldReward() const { return goldReward; }

	// 타겟 설정
	void SetTarget(Character* newTarget) { target = newTarget; }
	Character* GetTarget() const { return target; }

	// 행동 패턴
	BehaviorType GetBehavior() const { return behavior; }
	void  SetBehavior(BehaviorType newBehavior) { behavior = newBehavior; }

	// 쿨다운
	bool CanAttack() const { return currentCooldown <= 0.0f; }
	void ResetCooldown() { currentCooldown = attackCooldown; }

	// 몬스터 사망 시
	void Die() override;

	// 색상 설정
	void SetColor(const sf::Color& color);

};