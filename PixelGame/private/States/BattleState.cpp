#include "../public/States/BattleState.h"
#include "../public/Utils/Constants.h"
#include <iostream>
#include <sstream>
#include <vector>

BattleState::BattleState(Player* playerPtr, std::unique_ptr<Monster> enemyPtr)
	: player(playerPtr),
	enemy(std::move(enemyPtr)),
	fleeSuccess(false),
	battleEnded(false),
	battleEndTimer(0.0f),
	currentMousePos(0, 0),
	playerShakeAmount(0.0f),
	enemyShakeAmount(0.0f),
	waitingForEnemyTurn(false),
	enemyTurnDelay(1.5f),
	enemyTurnTimer(0.0f)
{}

void BattleState::Enter()
{

	std::cout << "\n=== Entering Battle ===" << std::endl;

	bool fontLoaded = false;

	// 폰트 경로
	std::vector<std::string> fontPaths = {

		"C:/Windows/Fonts/arial.ttf",
		"C:/WIndows/Fonts/malgun.ttf",
		"C:/Windows/Fonts/gulim.ttf",
		"arial.ttf",
		"/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"

	};

	for (const auto& path : fontPaths) {

		if (font.loadFromFile(path)) {

			std::cout << "Font loaded successfully from: " << path << std::endl;
			fontLoaded = true;
			break;

		}
	
	}

	if (!fontLoaded) {

		std::cout << "Warning: Font not loaded!" << std::endl;

	}

	// 액션 생성
	attackAction = std::make_unique<AttackAction>();
	defendAction = std::make_unique<DefendAction>(5);
	fleeAction = std::make_unique<FleeAction>(&fleeSuccess);

	// 적의 타겟 설정
	if (enemy) {

		enemy->SetTarget(player);

	}

	// UI 초기화
	InitializeUI();

	// 전투 시작
	InitializeBattle();

	AddToLog("Battle started!");
	AddToLog("Choose your action!");

	std::cout << "\n=== TURN: PLAYER ===" << std::endl;

}

void BattleState::Exit()
{

	std::cout << "=== Exiting Battle ===" << std::endl;

}

void BattleState::Update(float deltaTime)
{

	// 애니메이션 업데이트
	UpdateVisuals(deltaTime);

	// UI 업데이트
	UpdateUI();

	// 버튼 업데이트
	for (auto& button : actionButtons) {

		button->Update(currentMousePos);

	}

	// 적 턴 딜레이 처리
	if (waitingForEnemyTurn) {

		enemyTurnTimer += deltaTime;

		if (enemyTurnTimer >= enemyTurnDelay) {

			waitingForEnemyTurn = false;
			PerformEnemyTurn();

		}

		return;

	}

	// 전투 종료 처리
	if (battleEnded) {

		battleEndTimer += deltaTime;

		// 2초 후 자동으로 State 종료
		if (battleEndTimer >= 2.0f) {

			std::cout << "\nReturning to exploration..." << std::endl;
			shouldExit = true;

		}

	}
	else {

		// 전투 종료 체크
		auto result = battleSystem->GetResult();
		if (result != BattleSystem::BattleResult::Ongoing) {

			EndBattle();

		}

	}
}

void BattleState::HandleInput(const sf::Event& event)
{

	if (event.type == sf::Event::KeyPressed) {

		if (event.key.code == sf::Keyboard::Escape) {

			shouldExit = true;

		}

	}

	// 마우스 움직임
	if (event.type == sf::Event::MouseMoved) {

		currentMousePos.x = event.mouseMove.x;
		currentMousePos.y = event.mouseMove.y;

	}

	// 마우스 클릭
	if (event.type == sf::Event::MouseButtonPressed) {

		if (event.mouseButton.button == sf::Mouse::Left) {

			sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);

			for (auto& button : actionButtons) {

				if (button->HandleClick(mousePos)) {

					break;

				}

			}

		}

	}

	// 마우스 릴리즈
	if (event.type == sf::Event::MouseButtonReleased) {

		if (event.mouseButton.button == sf::Mouse::Left) {

			for (auto& button : actionButtons) {

				button->HandleRelease();

			}

		}

	}

}

void BattleState::Render(sf::RenderWindow& window)
{

	// 캐릭터
	window.draw(playerVisual);
	window.draw(enemyVisual);

	// HP 바
	window.draw(playerHPBarBg);
	window.draw(playerHPBar);
	window.draw(enemyHPBarBg);
	window.draw(enemyHPBar);

	// 버튼
	for (auto& button : actionButtons) {

		button->Render(window);

	}

	// UI 텍스트
	if (font.getInfo().family != "") {

		window.draw(playerInfoText);
		window.draw(enemyInfoText);
		window.draw(turnInfoText);
		window.draw(logText);

	}

}

void BattleState::InitializeUI()
{

	// 캐릭터 비주얼 설정
	playerOriginalPos = sf::Vector2f(150.0f, 350.0f);
	enemyOriginalPos = sf::Vector2f(600.0f, 200.0f);

	playerVisual.setSize(sf::Vector2f(80.0f, 80.0f));
	playerVisual.setFillColor(sf::Color::Cyan);
	playerVisual.setPosition(playerOriginalPos);

	enemyVisual.setSize(sf::Vector2f(80.0f, 80.0f));
	enemyVisual.setFillColor(sf::Color(139, 69, 19));
	enemyVisual.setPosition(enemyOriginalPos);

	// Hp 바 설정
	playerHPBarBg.setSize(sf::Vector2f(200.0f, 20.0f));
	playerHPBarBg.setFillColor(sf::Color(50, 50, 50));
	playerHPBarBg.setPosition(100.0f, 320.0f);

	enemyHPBarBg.setSize(sf::Vector2f(200.0f, 20.0f));
	enemyHPBarBg.setFillColor(sf::Color(50, 50, 50));
	enemyHPBarBg.setPosition(550.0f, 170.0f);

	// HP 바
	playerHPBar.setSize(sf::Vector2f(200.0f, 20.0f));
	playerHPBar.setFillColor(sf::Color::Green);
	playerHPBar.setPosition(100.0f, 320.0f);

	enemyHPBar.setSize(sf::Vector2f(200.0f, 20.0f));
	enemyHPBar.setFillColor(sf::Color::Green);
	enemyHPBar.setPosition(550.0f, 170.0f);

	// 폰트 포인터
	sf::Font* fontPtr = (font.getInfo().family != "") ? &font : nullptr;

	if (fontPtr) {

		// 플레이어 정보
		playerInfoText.setFont(font);
		playerInfoText.setCharacterSize(16);
		playerInfoText.setFillColor(sf::Color::White);
		playerInfoText.setPosition(100.0f, 295.0f);

		// 적 정보
		enemyInfoText.setFont(font);
		enemyInfoText.setCharacterSize(16);
		enemyInfoText.setFillColor(sf::Color::White);
		enemyInfoText.setPosition(550.0f, 145.0f);

		// 턴 정보
		turnInfoText.setFont(font);
		turnInfoText.setCharacterSize(24);
		turnInfoText.setFillColor(sf::Color::Cyan);
		turnInfoText.setPosition(300.0f, 50.0f);

		// 전투 로그
		logText.setFont(font);
		logText.setCharacterSize(16);
		logText.setFillColor(sf::Color::Yellow);
		logText.setPosition(50.0f, 450.0f);

	}
	// 액션 버튼
	auto fightBtn = std::make_unique<Button>(
		sf::Vector2f(50.0f, 520.0f),
		sf::Vector2f(150.0f, 50.0f),
		"FIGHT",
		fontPtr
	);
	fightBtn->SetOnClick([this]() {

		if (!battleEnded && battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {

			AddToLog("You attack!");
			battleSystem->ExecutePlayerAction(attackAction.get());
			ShakeCharacter(false, 10.0f);
			PerformPlayerTurn();

		}

	});

	fightBtn->SetColors(
		sf::Color(100, 50, 50),
		sf::Color(150, 70, 70),
		sf::Color(80, 40, 40),
		sf::Color(50, 30, 30)
	);

	actionButtons.push_back(std::move(fightBtn));

	// 액트 버튼 (TODO : 다양한 기능 확장)
	auto actBtn = std::make_unique<Button>(
		sf::Vector2f(220.0f, 520.0f),
		sf::Vector2f(150.0f, 50.0f),
		"ACT",
		fontPtr
	);

	actBtn->SetOnClick([this]() {

		if (!battleEnded && battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {

			AddToLog("You defend!");
			battleSystem->ExecutePlayerAction(defendAction.get());
			PerformPlayerTurn();

		}

	});

	actBtn->SetColors(
		sf::Color(100, 100, 50),
		sf::Color(150, 150, 70),
		sf::Color(80, 80, 40),
		sf::Color(50, 50, 30)
	);

	actionButtons.push_back(std::move(actBtn));

	// 아이템 버튼
	auto itemBtn = std::make_unique<Button>(
		sf::Vector2f(390.0f, 520.0f),
		sf::Vector2f(150.0f, 50.0f),
		"ITEM",
		fontPtr
	);

	itemBtn->SetOnClick([this]() {

		AddToLog("No items available!");

	});

	itemBtn->SetColors(
		sf::Color(50, 100, 50),
		sf::Color(70, 150, 70),
		sf::Color(40, 80, 40),
		sf::Color(30, 50, 30)
	);

	itemBtn->SetEnabled(false); // TODO : 아이템 시스템 구현
	actionButtons.push_back(std::move(itemBtn));

	// 메르시 버튼
	auto mercyBtn = std::make_unique<Button>(
		sf::Vector2f(560.0f, 520.0f),
		sf::Vector2f(150.0f, 50.0f),
		"MERCY",
		fontPtr
	);

	mercyBtn->SetOnClick([this]() {

		if (!battleEnded && battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {

			AddToLog("Trying to flee...");
			battleSystem->ExecutePlayerAction(fleeAction.get());
			battleSystem->SetFleeSuccessful(fleeSuccess);

			auto result = battleSystem->CheckBattleEnd();
			if (result == BattleSystem::BattleResult::Fled) {

				AddToLog("Fled successfully!");
				EndBattle();

			}
			else {

				AddToLog("Failed to flee!");
				PerformPlayerTurn();

			}
		}

	});

	mercyBtn->SetColors(
		sf::Color(100, 100, 50),
		sf::Color(150, 70, 150),
		sf::Color(80, 40, 80),
		sf::Color(50, 30, 50)
	);

	actionButtons.push_back(std::move(mercyBtn));

}

void BattleState::InitializeBattle()
{

	battleSystem = std::make_unique<BattleSystem>(player, enemy.get());
	battleSystem->StartBattle();
	battleEnded = false;
	fleeSuccess = false;
	battleEndTimer = 0.0f;

}

void BattleState::UpdateVisuals(float deltaTime)
{

	// 흔들림 효과 감쇠
	if (playerShakeAmount > 0.0f) {

		playerShakeAmount -= deltaTime * 50.0f;
		if (playerShakeAmount < 0.0f) playerShakeAmount = 0.0f;

		float offsetX = (rand() % 100 / 100.0f - 0.5f) * playerShakeAmount;
		float offsetY = (rand() % 100 / 100.0f - 0.5f) * playerShakeAmount;
		playerVisual.setPosition(playerOriginalPos.x + offsetX, playerOriginalPos.y + offsetY);

	}
	else {

		playerVisual.setPosition(playerOriginalPos);

	}

	if (enemyShakeAmount > 0.0f) {

		enemyShakeAmount -= deltaTime * 50.0f;
		if (enemyShakeAmount < 0.0f) enemyShakeAmount = 0.0f;

		float offsetX = (rand() % 100 / 100.0f - 0.5f) * enemyShakeAmount;
		float offsetY = (rand() % 100 / 100.0f - 0.5f) * enemyShakeAmount;
		enemyVisual.setPosition(enemyOriginalPos.x + offsetX, enemyOriginalPos.y + offsetY);

	}
	else {

		enemyVisual.setPosition(enemyOriginalPos);

	}

	// HP 바 업데이트
	if (player) {

		float playerHPPercent = player->GetHPPercent();
		playerHPBar.setSize(sf::Vector2f(200.0f * playerHPPercent, 20.0f));

		if (playerHPPercent > 0.6f) {

			playerHPBar.setFillColor(sf::Color::Green);

		}
		else if (playerHPPercent > 0.3f) {

			playerHPBar.setFillColor(sf::Color::Yellow);

		}
		else {

			playerHPBar.setFillColor(sf::Color::Red);

		}

		if (!player->IsAlive()) {

			playerVisual.setFillColor(sf::Color(50, 50, 50));

		}

	}

	if (enemy) {

		float enemyHPPercent = enemy->GetHPPercent();
		enemyHPBar.setSize(sf::Vector2f(200.0f * enemyHPPercent, 20.0f));

		if (enemyHPPercent > 0.6f) {

			enemyHPBar.setFillColor(sf::Color::Green);

		}
		else if (enemyHPPercent > 0.3f) {

			enemyHPBar.setFillColor(sf::Color::Yellow);

		}
		else {

			enemyHPBar.setFillColor(sf::Color::Red);

		}

		if (!enemy->IsAlive()) {

			enemyVisual.setFillColor(sf::Color(50, 50, 50));

		}

	}

}

void BattleState::UpdateUI()
{

	if (font.getInfo().family == "") {

		// 폰트가 없을 때 콘솔에 상태 출력
		static int lastTurnPrinted = -1;
		static bool lastBattleEndedState = false;

		// 턴이 바뀌거나 전투가 종료되었을 때 출력
		int currentTurn = battleSystem ? battleSystem->GetTurnCount() : 0;
		if (currentTurn != lastTurnPrinted || battleEnded != lastBattleEndedState) {

			std::cout << "\n=== BATTLE STATUS ===" << std::endl;

			if (player) {

				std::cout << "PLAYER: " << player->GetName() << " Lv." << player->GetLevel() << std::endl;
				std::cout << "  HP: " << player->GetHP() << "/" << player->GetMaxHP() << std::endl;
				std::cout << "  DEF: " << player->GetDefense() << " (Total: " << player->GetTotalDefense() << ")" << std::endl;

			}

			if (enemy) {

				std::cout << "ENEMY: " << enemy->GetName() << " Lv." << enemy->GetLevel() << std::endl;
				std::cout << "  HP: " << enemy->GetHP() << "/" << enemy->GetMaxHP() << std::endl;

			}

			if (!battleEnded) {

				if (battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {

					std::cout << "\n>>> YOUR TURN - Click a button! <<<" << std::endl;
				
				}
				else if (waitingForEnemyTurn) {
					
					std::cout << "\n>>> ENEMY TURN - Waiting... <<<" << std::endl;
				
				}

			}

			lastTurnPrinted = currentTurn;
			lastBattleEndedState = battleEnded;

		}

		return;

	}

	// 플레이어 정보
	if (player) {

		std::stringstream ss;
		ss << player->GetName() << " Lv." << player->GetLevel() << "\n" << "HP: " << player->GetHP() << "/" << player->GetMaxHP();
		playerInfoText.setString(ss.str());

	}

	// 적 정보
	if (enemy) {

		std::stringstream ss;
		ss << enemy->GetName() << " Lv." << enemy->GetLevel() << "\n" << "HP: " << enemy->GetHP() << "/" << enemy->GetMaxHP();
		enemyInfoText.setString(ss.str());

	}

	// 턴 정보
	if (!battleEnded) {

		if (battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {

			turnInfoText.setString("YOUR TURN");
			turnInfoText.setFillColor(sf::Color::Cyan);

		}
		else {

			turnInfoText.setString("ENEMY TURN");
			turnInfoText.setFillColor(sf::Color::Red);

		}

		// 버튼 활성/비활성화
		bool playerTurn = battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player;
		for (size_t i = 0; i < actionButtons.size(); i++) {

			// 아이템 버튼 미구현
			if (i != 2){

				actionButtons[i]->SetEnabled(playerTurn);

			}

		}

	}
	else {

		auto result = battleSystem->GetResult();
		if (result == BattleSystem::BattleResult::PlayerWin) {

			turnInfoText.setString("VICTORY!");
			turnInfoText.setFillColor(sf::Color::Green);

		}
		else if (result == BattleSystem::BattleResult::PlayerLose) {

			turnInfoText.setString("DEFEAT!");
			turnInfoText.setFillColor(sf::Color::Red);

		}
		else if (result == BattleSystem::BattleResult::Fled) {

			turnInfoText.setString("ESCAPED!");
			turnInfoText.setFillColor(sf::Color::Yellow);

		}

		// 모든 버튼 활성화
		for (auto& button : actionButtons) {

			button->SetEnabled(false);

		}

	}

	// 전투 로그
	std::stringstream logStream;
	for (const auto& line : battleLog) {

		logStream << line << "\n";

	}

	logText.setString(logStream.str());

}

void BattleState::AddToLog(const std::string& message)
{

	battleLog.push_back(message);

	if (battleLog.size() > maxLogLines) {

		battleLog.pop_front();

	}

}

void BattleState::PerformPlayerTurn()
{

	if (battleSystem->GetResult() == BattleSystem::BattleResult::Ongoing) {

		battleSystem->EndTurn();
		
		waitingForEnemyTurn = true;
		enemyTurnTimer = 0.0f;

		std::cout << "\n=== TURN: ENEMY ===" << std::endl;

	}

}

void BattleState::PerformEnemyTurn()
{

	AddToLog(enemy->GetName() + "attacks!");
	battleSystem->ExecuteEnemyTurn();
	ShakeCharacter(true, 10.0f);

	std::cout << "\n=== TURN: PLAYER ===" << std::endl;

	if (battleSystem->GetResult() == BattleSystem::BattleResult::Ongoing) {

		battleSystem->EndTurn();
		AddToLog("Your turn!");

	}

}

void BattleState::EndBattle()
{

	battleEnded = true;

	auto result = battleSystem->GetResult();
	if (result == BattleSystem::BattleResult::PlayerWin) {

		battleSystem->ProcessVictoryRewards();
		AddToLog("You won the battle!");

	}
	else if (result == BattleSystem::BattleResult::PlayerLose) {

		AddToLog("You were defeated...");

	}
	else if (result == BattleSystem::BattleResult::Fled) {

		AddToLog("You run away!");

	}


}

void BattleState::ShakeCharacter(bool isPlayer, float amount)
{

	if (isPlayer) {

		playerShakeAmount = amount;

	}
	else {

		enemyShakeAmount = amount;

	}
}
