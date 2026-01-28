#pragma once

#include "IGameState.h"
#include "../Entities/Player.h"
#include "../Entities/Monster.h"
#include "../Battle/BattleSystem.h"
#include "../Battle/UI/Button.h"
#include "../Battle/Actions/AttackAction.h"
#include "../Battle/Actions/DefendAction.h"
#include "../Battle/Actions/FleeAction.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <deque>

class BattleState : public IGameState {

private:

	// 전투 참가자
	Player* player;
	std::unique_ptr<Monster> enemy;

	// 전투 시스템
	std::unique_ptr<BattleSystem> battleSystem;

	// 액션들
	std::unique_ptr<AttackAction> attackAction;
	std::unique_ptr<DefendAction> defendAction;
	std::unique_ptr<FleeAction> fleeAction;

	bool fleeSuccess;
	bool battleEnded;
	float battleEndTimer;

	// UI
	sf::Font font;
	std::vector<std::unique_ptr<Button>> actionButtons;

	// 전투 로그
	std::deque<std::string> battleLog;
	const size_t maxLogLines = 5;
	sf::Text logText;

	// 캐릭터 정보 표시
	sf::Text playerInfoText;
	sf::Text enemyInfoText;
	sf::Text turnInfoText;

	// 비주얼
	sf::RectangleShape playerVisual;
	sf::RectangleShape enemyVisual;

	// HP 바
	sf::RectangleShape playerHPBar;
	sf::RectangleShape playerHPBarBg;
	sf::RectangleShape enemyHPBar;
	sf::RectangleShape enemyHPBarBg;

	// 마우스 위치
	sf::Vector2i currentMousePos;

	// 애니메이션
	float playerShakeAmount;
	float enemyShakeAmount;
	sf::Vector2f playerOriginalPos;
	sf::Vector2f enemyOriginalPos;

	// 턴 딜레이
	bool waitingForEnemyTurn;
	float enemyTurnDelay;
	float enemyTurnTimer;

	// 메서드
	void InitializeUI();
	void InitializeBattle();
	void UpdateVisuals(float deltaTime);
	void UpdateUI();
	void AddToLog(const std::string& message);
	void PerformPlayerTurn();
	void PerformEnemyTurn();
	void EndBattle();

	// 애니메이션
	void ShakeCharacter(bool isPlayer, float amount);

public:

	BattleState(Player* playerPtr, std::unique_ptr<Monster> enemyPtr);
	~BattleState() override = default;

	void Enter() override;
	void Exit() override;
	void Update(float deltaTime) override;
	void HandleInput(const sf::Event& event) override;
	void Render(sf::RenderWindow& window) override;

};