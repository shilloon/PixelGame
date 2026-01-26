#pragma once

#include "Monster.h"

// LSP
class Boss : public Monster {

private:

	// 보스 전용 속성
	std::string title;
	int phase;
	int maxPhases;

	// 페이즈별 HP 임계값
	std::vector<float> phaseThresholds;

	// 특수 스킬 쿨다운
	float specialSkillCooldown;
	float currentSpecialCooldown;

	// 보스 크기
	float sizeMultiplier;

public:

	Boss();
	Boss(const std::string& name, const std::string& title, const sf::Vector2f& pos, int hp, int attack, int defense, int level, int expReward, int goldReward);
	~Boss() override = default;

	// AI 오버라이드 (보스의 패턴)
	void Update(float deltaTime) override;
	void PerformAI(float deltaTime) override;

	// 보스 전용 핸들
	virtual void UseSpecialSkill();
	virtual void ChangePhase(int newPhase);
	void CheckPhaseTransition();

	// Getter 함수
	const std::string& GetTitle() const { return title; }
	int GetPhase() const { return phase; }
	int GetMaxPhase() const { return maxPhases; }
	bool CanUseSpecialSkill() const { return currentSpecialCooldown <= 0.0f; }

	// 보스 등장 연출
	virtual void OnEncounter();

	// 보스 사망 연출
	void Die() override;

};