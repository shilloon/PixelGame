#include "../public/Entities/Monster.h"
#include <iostream>
#include <cmath>

Monster::Monster()
	: Character("Slime", sf::Vector2f(0.0f, 0.0f), 50, 8, 2, 1),
	expReward(10),
	goldReward(5),
	behavior(BehaviorType::Aggressive),
	attackCooldown(2.0f),
	currentCooldown(0.0f),
	target(nullptr),
	baseColor(sf::Color::Green)
{

	visualShape.setSize(sf::Vector2f(32.0f, 32.0f));
	visualShape.setFillColor(baseColor);
	visualShape.setOutlineColor(sf::Color::Red);
	visualShape.setOutlineThickness(2.0f);
	visualShape.setOrigin(16.0f, 16.0f);

	UpdateVisual();

}

Monster::Monster(const std::string& name, const sf::Vector2f& pos, int hp, int attack, int defense, int level, int expReward, int goldReward, BehaviorType behavior)
	: Character(name, pos, hp, attack, defense, level),
	expReward(expReward),
	goldReward(goldReward),
	behavior(behavior),
	attackCooldown(2.0f),
	currentCooldown(0.0f),
	target(nullptr),
	baseColor(sf::Color::Green)
{

	visualShape.setSize(sf::Vector2f(32.0f, 32.0f));
	visualShape.setFillColor(baseColor);
	visualShape.setOutlineColor(sf::Color::Red);
	visualShape.setOutlineThickness(2.0f);
	visualShape.setOrigin(16.0f, 16.0f);

	UpdateVisual();

}

void Monster::Update(float deltaTime)
{

	if (!IsAlive()) {

		return;

	}

	// 쿨다운 감소
	if (currentCooldown > 0.0f) {

		currentCooldown -= deltaTime;

	}

	// AI 실행
	PerformAI(deltaTime);

	UpdateVisual();

}

void Monster::Render(sf::RenderWindow& window)
{

	window.draw(visualShape);

}

void Monster::PerformAI(float DeltaTime)
{

	if (!target || !target->IsAlive()) {

		return;

	}

	// 행동 패턴에 따른 AI
	switch (behavior) {

	case BehaviorType::Passive:
		break;

	case BehaviorType::Aggressive:

		// 쿨다운이 끝날 시 공격
		if (CanAttack()) {

			AttackTarget();

		}

		break;

	case BehaviorType::Defensive:

		// TODO : 타겟이 공격했을 때 반격
		if (CanAttack()) {

			AttackTarget();

		}

		break;
	
	}

}

void Monster::AttackTarget()
{

	if (!target || !target->IsAlive() || !CanAttack()) {

		return;

	}

	std::cout << "\n[Monster AI] " << name << " attacks " << target->GetName() << "!" << std::endl;

	int damage = CalculateDamage();
	target->TakeDamage(damage);

	ResetCooldown();

}

void Monster::Die()
{

	Character::Die();

	std::cout << "\n>>> " << name << " has been defeated! <<<" << std::endl;
	std::cout << "Rewards: " << expReward << " EXP, " << goldReward << " Gold" << std::endl;

}

void Monster::SetColor(const sf::Color& color)
{

	baseColor = color;
	visualShape.setFillColor(color);

}

void Monster::UpdateVisual()
{

	visualShape.setPosition(position);

	if (!IsAlive()) {

		visualShape.setFillColor(sf::Color(50, 50, 50));

	}
	else {

		visualShape.setFillColor(baseColor);

	}

}