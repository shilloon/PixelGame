#pragma once

#include "Entity.h"
#include <vector>
#include <memory>

class IItem;

// SRP - 전투 가능한 캐릭터의 스탯과 전투 관련 기능 관리
class Character : public Entity {

protected:

	// 스탯
	int level;
	int hp;
	int maxHp;
	int attack;
	int defense;
	int exp;

	// 임시 스탯 버프
	int tempDefenseBonus;

	// 인벤토리
	std::vector<std::shared_ptr<IItem>> inventory;
	int maxInventorySize;

public:
	
	Character();
	Character(const std::string& name, const sf::Vector2f& pos, int hp, int attack, int defense, int level = 1);
	virtual ~Character() = default;

	// 전투 관련
	virtual void TakeDamage(int damage);
	virtual int CalculateDamage() const;
	virtual void Heal(int amount);
	virtual bool IsAlive() const;
	virtual void Die();

	// 레벨/경험치
	virtual void GainExp(int amount);
	virtual void LevelUp();
	virtual int GetExpForNextLevel() const;

	// 임시 버프 관리
	void AddTempDefense(int amount);
	void ClearTempBuffs();
	int GetTotalDefense() const;

	// Getter
	int GetLevel() const { return level; }
	int GetHP() const { return hp; }
	int GetMaxHP() const { return maxHp; }
	int GetAttack() const { return attack; }
	int GetDefense() const { return defense; }
	int GetExp() const { return exp; }
	float GetHPPercent() const { return static_cast<float>(hp) / maxHp; }

	// Setter
	void SetHP(int newHp);
	void SetMaxHP(int newMaxHp);
	void SetAttack(int newAttack) { attack = newAttack; }
	void SetDefense(int newDefense) { defense = newDefense; }
	void SetLevel(int newLevel) { level = newLevel; }

};