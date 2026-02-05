#pragma once

#include "IGameState.h"
#include "BattleState.h"
#include "Core/GameStateManager.h"
#include "Entities/Player.h"
#include "Map/Map.h"
#include "Map/MapFactory.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class ExplorationState : public IGameState {

private:

	std::shared_ptr<Player> player;
	std::unique_ptr<Map> currentMap;

	// 카메라/뷰
	sf::View camera;

	// 랜덤 인카운터
	float encounterChance; // 풀밭 한 칸당 조우 확률
	float encounterCooldown; // 조우 후 쿨다운
	float encounterTimer;
	sf::Vector2i lastEncounterTile; // 마지막 조우 타일 ( 같은 타일 연속 방지 )

	// UI
	sf::Font font;
	sf::Text infoText;
	sf::Text instructionText;
	sf::Text mapTransitionText;

	// 맵 전환
	bool isTransitioning;
	float transitionTimer;
	float transitionDuration;
	std::string nextMapName;
	sf::Vector2i nextMapSpawnPos;

	// 턴 딜레이
	bool waitingForEnemyTurn;
	float enemyTurnDelay;
	float enemyTurnTimer;

	// 상호작용
	sf::Text interactionPrompt;
	bool showInteractionPrompt;
	sf::Vector2i nearbyChestPos;
	sf::Vector2i nearbyShopPos;

	// 상점 관련
	float shopEntryCooldown;
	float shopEntryTimer;
	sf::Vector2i lastShopPosition;

	// 메서드
	void CheckRandomEncounter();
	void CheckDoorTransition();
	void CheckNearbyChest();
	void CheckShopEntry();
	void OpenChest();
	void TransitionToMap(const std::string& mapName, const sf::Vector2i& spawnPos);
	void InitiateBattle(std::unique_ptr<Monster> enemy);
	void UpdateCamera();
	void UpdateUI();
	void UpdateStatsDisplay();

	// 스탯 화면
	bool showStats;
	sf::RectangleShape statsBackground;
	sf::Text statsTitle;
	sf::Text statsContent;

public:

	ExplorationState(std::shared_ptr<Player> playerPtr, std::unique_ptr<Map> map);
	~ExplorationState() override = default;

	void Enter() override;
	void Exit() override;
	void Update(float deltaTime) override;
	void HandleInput(const sf::Event& event) override;
	void Render(sf::RenderWindow& window) override;

};