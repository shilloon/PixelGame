#include "../public/Battle/BattleSystem.h"
#include <iostream>

BattleSystem::BattleSystem(Player* playerPtr, Monster* enemyPtr)
	: player(playerPtr),
	enemy(enemyPtr),
	currentTurn(Turn::Player),
	result(BattleResult::Ongoing),
	fleeAttemped(false),
	fleeSuccessful(false),
	turnCount(0)
{}

void BattleSystem::StartBattle()
{

	std::cout << "\n======================================" << std::endl;
	std::cout << "        BATTLE START!    " << std::endl;
	std::cout << "======================================" << std::endl;
	std::cout << player->GetName() << " vs " << enemy->GetName() << std::endl;
	std::cout << "======================================\n" << std::endl;

	currentTurn = Turn::Player;
	result = BattleResult::Ongoing;
	turnCount = 1;

}

void BattleSystem::ExecutePlayerAction(IBattleAction* action)
{

	if (!action || currentTurn != Turn::Player) {

		return;

	}

	std::cout << "\n--- TURN " << turnCount << " ---" << std::endl;
	std::cout << "[Player's Turn]" << std::endl;

	action->Execute(player, enemy);

	// 전투 종료 체크
	result = CheckBattleEnd();

}

void BattleSystem::ExecuteEnemyTurn()
{

	if (currentTurn != Turn::Enemy || result != BattleResult::Ongoing) {

		return;

	}

	std::cout << "\n[Enemy's Turn]" << std::endl;

	if (enemy && enemy->IsAlive() && player && player->IsAlive()) {

		std::cout << "[Monster AI] " << enemy->GetName() << " attacks " << player->GetName() << "!" << std::endl;

		int damage = enemy->CalculateDamage();
		player->TakeDamage(damage);

	}

	// 전투 종료 체크
	result = CheckBattleEnd();

}

void BattleSystem::EndTurn()
{

	// TODO: 상태 효과 시스템 추가 시 여기에 적용

	if (currentTurn == Turn::Player) {

		if (enemy) {

			enemy->ClearTempBuffs();

		}
		currentTurn = Turn::Enemy;

	}
	else {

		if (player) {

			player->ClearTempBuffs();

		}

		currentTurn = Turn::Player;
		turnCount++;

	}

}

BattleSystem::BattleResult BattleSystem::CheckBattleEnd()
{
	
	// 도망 성공
	if (fleeSuccessful) {

		std::cout << "\n======================================" << std::endl;
		std::cout << "        Escaped form battle!" << std::endl;
		std::cout << "======================================" << std::endl;
		
		return BattleResult::Fled;

	}

	// 적 사망
	if (!enemy->IsAlive()) {

		std::cout << "\n======================================" << std::endl;
		std::cout << "         VICTORY!  " << std::endl;
		std::cout << "======================================" << std::endl;
		
		return BattleResult::PlayerWin;

	}

	// 플레이어 사망
	if (!player->IsAlive()) {

		std::cout << "\n======================================" << std::endl;
		std::cout << "      DEFEAT " << std::endl;
		std::cout << "======================================" << std::endl;

		return BattleResult::PlayerLose;

	}

	return BattleResult::Ongoing;

}

void BattleSystem::ProcessVictoryRewards()
{

	if (result != BattleResult::PlayerWin) {

		return;

	}

	int expReward = enemy->GetExpReward();
	int goldReward = enemy->GetGoldReward();

	std::cout << "\nRewards:" << std::endl;
	player->GainExp(expReward);
	player->AddGold(goldReward);

}
