#include "../public/Entities/Boss.h"
#include <iostream>

Boss::Boss()
	:Monster("Dragon", sf::Vector2f(0.0f, 0.0f), 300, 20, 10, 5, 100, 50, BehaviorType::Aggressive),
	title("The Acient"),
	phase(1),
	maxPhases(3),
	specialSkillCooldown(5.0f),
	currentSpecialCooldown(0.0f),
	sizeMultiplier(2.0f)
{

	// 페이즈 임계값 설정
	phaseThresholds = { 0.7, 0.4f };
	
	// 보스는 더 크게
	visualShape.setSize(sf::Vector2f(64.0f, 64.0f));
	visualShape.setOrigin(32.0f, 32.0f);
	visualShape.setOutlineThickness(3.0f);
	SetColor(sf::Color(150, 0, 150));

}

Boss::Boss(const std::string& name, const std::string& title, const sf::Vector2f& pos, int hp, int attack, int defense, int level, int expReward, int goldReward)
	: Monster(name, pos, hp, attack, defense, level, expReward, goldReward, BehaviorType::Aggressive),
	title(title),
	phase(1),
	maxPhases(3),
	specialSkillCooldown(5.0f),
	currentSpecialCooldown(0.0f),
	sizeMultiplier(2.0f)
{

	// 페이즈 임계값 설정
	phaseThresholds = { 0.7, 0.4f };

	// 보스는 더 크게
	visualShape.setSize(sf::Vector2f(64.0f, 64.0f));
	visualShape.setOrigin(32.0f, 32.0f);
	visualShape.setOutlineThickness(3.0f);
	SetColor(sf::Color(150, 0, 150));

}

void Boss::Update(float deltaTime)
{

	if (!IsAlive()) {

		return;

	}

	// 일반 쿨다운 감소
	if (currentCooldown > 0.0f) {

		currentCooldown -= deltaTime;

	}

	// 특수 스킬 쿨다운 감소
	if (currentSpecialCooldown > 0.0f) {

		currentSpecialCooldown -= deltaTime;

	}

	// 페이즈 전환 체크
	CheckPhaseTransition();

	// AI 실행
	PerformAI(deltaTime);

	UpdateVisual();

}

void Boss::PerformAI(float deltaTime)
{

	if (!target || !target->IsAlive()) {

		return;

	}

	// 특수 스킬 사용 가능하면 우선 사용
	if (CanUseSpecialSkill() && phase >= 2) {

		UseSpecialSkill();
		return;

	}

	// 일반 공격
	if (CanAttack()) {

		AttackTarget();

	}

}

void Boss::UseSpecialSkill()
{

	if (!target || !target->IsAlive()) {

		return;

	}

	std::cout << "\n!!! " << name << " " << title << " uses SPECIAL SKILL !!!" << std::endl;

	// 특수 스킬은 더 강력하게
	int damage = static_cast<int>(CalculateDamage() * 1.5f);
	target->TakeDamage(damage);

	currentSpecialCooldown = specialSkillCooldown;

	std::cout << ">>> Devastating attack! <<<" << std::endl;

}

void Boss::ChangePhase(int newPhase)
{

	if (newPhase > maxPhases || newPhase <= phase) {

		return;

	}

	phase = newPhase;

	std::cout << "\n====================" << std::endl;
	std::cout << " " << name << " " << title << std::endl;
	std::cout << " PHASE " << phase << " BEGINS!" << std::endl;
	std::cout << "====================" << std::endl;

	// 페이즈마다 능력치 강화
	int attackBoost = 5 * phase;
	int defenseBoost = 3 * phase;

	std::cout << "Attack +" << attackBoost << ", Defense +" << defenseBoost << std::endl;

	// 쿨다운 감소	
	attackCooldown *= 0.8f;

	// 색상 변경
	int colorShift = 30 * phase;
	SetColor(sf::Color(150 - colorShift, 0, 150 - colorShift));

}

void Boss::CheckPhaseTransition()
{

	float hpPercent = GetHPPercent();

	// 현재 페이즈에 해당하는 임계값 확인
	if (phase <= static_cast<int>(phaseThresholds.size())) {

		int thresholdIndex = phase - 1;
		if (hpPercent <= phaseThresholds[thresholdIndex] && phase < maxPhases) {

			ChangePhase(phase + 1);

		}

	}

}

void Boss::OnEncounter()
{

	std::cout << "\n============================================" << std::endl;
	std::cout << "            BOSS ENCOUNTER   " << std::endl;
	std::cout << "============================================" << std::endl;
	std::cout << " " << name << " " << title << std::endl;
	std::cout << " Level: " << level << std::endl;
	std::cout << " HP: " << maxHp << std::endl;
	std::cout << "============================================" << std::endl;

}

void Boss::Die()
{

	std::cout << "\n============================================" << std::endl;
	std::cout << "            BOSS DEFEATED! " << std::endl;
	std::cout << "============================================" << std::endl;
	std::cout << " " << name << " " << title << " has fallen!" << std::endl;
	std::cout << "  Rewards:" << std::endl;
	std::cout << "    - " << expReward << " EXP" << std::endl;
	std::cout << "    - " << goldReward << " Gold" << std::endl;
	std::cout << "============================================" << std::endl;

	Character::Die();

}
