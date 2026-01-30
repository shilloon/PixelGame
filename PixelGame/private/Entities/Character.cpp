#include "../public/Entities/Character.h"
#include <algorithm>
#include <cmath>
#include <iostream>

Character::Character()
	: Entity(), level(1), hp(100), maxHp(100), attack(10), defense(5), exp(0), maxInventorySize(20), tempDefenseBonus(0)
	{ }

Character::Character(const std::string & name, const sf::Vector2f & pos, int hp, int attack, int defense, int level)
	: Entity(name, pos), level(level), hp(hp), maxHp(hp), attack(attack), defense(defense), exp(0), maxInventorySize(20), tempDefenseBonus(0)
{}

void Character::TakeDamage(int damage)
{

	// 방어력 적용
	int totalDef = GetTotalDefense();
	int actualDamage = std::max(1, damage - totalDef);
	hp -= actualDamage;

	std::cout << name << "took " << actualDamage << " damage! ";

	if (tempDefenseBonus > 0) {

		std::cout << "(Blocked " << (damage - actualDamage) << " with " << totalDef << " defense) ";

	}

	if (hp <= 0) {

		hp = 0;
		std::cout << name << " has died!" << std::endl;
		Die();

	}
	else {

		std::cout << "HP: " << hp << "/" << maxHp << std::endl;

	}
}

int Character::CalculateDamage() const
{

	int baseDamage = attack;
	int variance = static_cast<int>(baseDamage * 0.2f);
	return baseDamage + (rand() % (variance * 2 + 1)) - variance;

}

void Character::Heal(int amount)
{

	hp += amount;
	if (hp > maxHp) {

		hp = maxHp;

	}

	std::cout << name << " healed " << amount << "HP! Current HP: " << hp << "/" << maxHp << std::endl;

}

bool Character::IsAlive() const
{

	return hp > 0;

}

void Character::Die()
{

	isActive = false;
	std::cout << name << " has been defeated!" << std::endl;

}

void Character::GainExp(int amount)
{

	exp += amount;
	std::cout << "\n" << name << " gained " << amount << " EXP!" << std::endl;
	std::cout << "Current EXP: " << exp << " / " << GetExpForNextLevel() << std::endl;

	// 레벨업 체크
	int expNeeded = GetExpForNextLevel();
	while (exp >= GetExpForNextLevel() && level < 99) {
		
		exp -= expNeeded; // 현재 레벨 경험치 차감
		LevelUp();
		expNeeded = GetExpForNextLevel(); // 다음 레벨 필요치 재계산

	}

	std::cout << "After level check - EXP: " << exp << " / " << GetExpForNextLevel() << std::endl;

}

void Character::LevelUp()
{

	level++;

	std::cout << "\n╔════════════════════════╗" << std::endl;
	std::cout << "║   ★ LEVEL UP! ★      ║" << std::endl;
	std::cout << "╚════════════════════════╝" << std::endl;
	std::cout << name << " reached Level " << level << "!" << std::endl;

	// 스탯 증가
	int hpIncrease = 10 + (level * 2);
	int attackIncrease = 2 + (level / 2);
	int defenseIncrease = 1 + (level / 3);

	maxHp += hpIncrease;
	attack += attackIncrease;
	defense += defenseIncrease;
	
	int oldHp = hp;
	hp = maxHp;

	std::cout << "\n[ Stat Increases ]" << std::endl;
	std::cout << "Max HP  +" << hpIncrease << "  (Total: " << maxHp << ")" << std::endl;
	std::cout << "Attack  +" << attackIncrease << "  (Total: " << attack << ")" << std::endl;
	std::cout << "Defense +" << defenseIncrease << "  (Total: " << defense << ")" << std::endl;
	std::cout << "\nHP fully restored! (" << oldHp << " → " << hp << ")" << std::endl;
	std::cout << "\nNext level requires " << GetExpForNextLevel() << " EXP." << std::endl;
	std::cout << "════════════════════════\n" << std::endl;

}

int Character::GetExpForNextLevel() const
{
	
	// 레벨이 오를수록 필요 경험치 증가
	return static_cast<int>(50 * std::pow(1.5, level - 1));

}

void Character::AddTempDefense(int amount)
{

	tempDefenseBonus += amount;
	std::cout << name << "'s defense temporarily increased by " << amount << "!" << std::endl;

}

void Character::ClearTempBuffs()
{

	if (tempDefenseBonus > 0) {

		std::cout << name << "'s temporary defense bonus wore off." << std::endl;

	}

	tempDefenseBonus = 0;

}

int Character::GetTotalDefense() const
{
	
	return defense + tempDefenseBonus;

}

void Character::SetHP(int newHp)
{

	hp = std::max(0, std::min(newHp, maxHp));

}

void Character::SetMaxHP(int newMaxHp)
{

	maxHp = std::max(1, newMaxHp);
	if (hp > maxHp) {

		hp = maxHp;

	}

}
