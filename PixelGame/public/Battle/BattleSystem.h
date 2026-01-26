#pragma once

#include "../Entities/Character.h"
#include "../Entities/Player.h"
#include "../Entities/Monster.h"
#include "IBattleAction.h"
#include <memory>

// SRP - 전투 로직
class BattleSystem {

public:

	enum class BattleResult {

		Ongoing,
		PlayerWin,
		PlayerLose,
		Fled

	};

	enum class Turn {

		Player,
		Enemy

	};

private:

	Player* player;
	Monster* enemy;

	Turn currentTurn;
	BattleResult result;

	bool fleeAttemped;
	bool fleeSuccessful;

	int turnCount;

public:

	BattleSystem(Player* playerPtr, Monster* enemyPtr);
	~BattleSystem() = default;

	// 전투 진행
	void StartBattle();
	void ExecutePlayerAction(IBattleAction* action);
	void ExecuteEnemyTurn();
	void EndTurn();

	// 전투 종료 체크
	BattleResult CheckBattleEnd();

	// Getters
	Turn GetCurrentTurn() const { return currentTurn; }
	BattleResult GetResult() const { return result; }
	bool IsFleeSuccessful() const { return fleeSuccessful; }
	int GetTurnCount() const { return turnCount; }

	// Setter
	void SetFleeSuccessful(bool success) { fleeSuccessful = success; }

	// 전투 종료 후 보상 처리
	void ProcessVictoryRewards();

};