#include "../public/States/TestBattleState.h"
#include "../public/Utils/Constants.h"
#include <iostream>
#include <sstream>

TestBattleState::TestBattleState()
    : fleeSuccess(false),
    battleEnded(false) {
}

void TestBattleState::Enter() {
    std::cout << "\n=== Battle System Test ===" << std::endl;

    // 플레이어 생성
    player = std::make_unique<Player>("Hero", sf::Vector2f(200.0f, 400.0f));
    player->SetLevel(5);
    player->SetHP(100);
    player->SetMaxHP(100);
    player->SetAttack(20);
    player->SetDefense(8);

    // 적 생성
    enemy = std::make_unique<Monster>(
        "Goblin Warrior", sf::Vector2f(600.0f, 200.0f),
        80, 15, 5, 3,
        50, 30,
        Monster::BehaviorType::Aggressive
    );
    enemy->SetColor(sf::Color(139, 69, 19));
    enemy->SetTarget(player.get());

    // 액션 생성
    attackAction = std::make_unique<AttackAction>();
    defendAction = std::make_unique<DefendAction>(5);
    fleeAction = std::make_unique<FleeAction>(&fleeSuccess);

    // 전투 시스템 초기화
    InitializeBattle();

    // 폰트 로드
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Warning: Could not load font" << std::endl;
    }

    // 비주얼 설정
    playerVisual.setSize(sf::Vector2f(80.0f, 80.0f));
    playerVisual.setFillColor(sf::Color::Cyan);
    playerVisual.setPosition(150.0f, 350.0f);

    enemyVisual.setSize(sf::Vector2f(80.0f, 80.0f));
    enemyVisual.setFillColor(sf::Color(139, 69, 19));
    enemyVisual.setPosition(570.0f, 150.0f);

    // HP 바 배경
    playerHPBarBg.setSize(sf::Vector2f(200.0f, 20.0f));
    playerHPBarBg.setFillColor(sf::Color(50, 50, 50));
    playerHPBarBg.setPosition(100.0f, 320.0f);

    enemyHPBarBg.setSize(sf::Vector2f(200.0f, 20.0f));
    enemyHPBarBg.setFillColor(sf::Color(50, 50, 50));
    enemyHPBarBg.setPosition(500.0f, 120.0f);

    // HP 바
    playerHPBar.setSize(sf::Vector2f(200.0f, 20.0f));
    playerHPBar.setFillColor(sf::Color::Green);
    playerHPBar.setPosition(100.0f, 320.0f);

    enemyHPBar.setSize(sf::Vector2f(200.0f, 20.0f));
    enemyHPBar.setFillColor(sf::Color::Green);
    enemyHPBar.setPosition(500.0f, 120.0f);

    // UI 텍스트
    if (font.getInfo().family != "") {
        instructionText.setFont(font);
        instructionText.setString(
            "=== Battle System Test ===\n"
            "1: Attack\n"
            "2: Defend\n"
            "3: Flee\n"
            "R: Restart Battle\n"
            "ESC: Exit"
        );
        instructionText.setCharacterSize(18);
        instructionText.setFillColor(sf::Color::White);
        instructionText.setPosition(10.0f, 10.0f);

        battleInfoText.setFont(font);
        battleInfoText.setCharacterSize(16);
        battleInfoText.setFillColor(sf::Color::Yellow);
        battleInfoText.setPosition(10.0f, 480.0f);

        turnInfoText.setFont(font);
        turnInfoText.setCharacterSize(24);
        turnInfoText.setFillColor(sf::Color::Cyan);
        turnInfoText.setPosition(300.0f, 270.0f);
    }

    std::cout << "Battle initialized!" << std::endl;
    std::cout << "Press number keys to perform actions" << std::endl;
}

void TestBattleState::InitializeBattle() {
    battleSystem = std::make_unique<BattleSystem>(player.get(), enemy.get());
    battleSystem->StartBattle();
    battleEnded = false;
    fleeSuccess = false;
}

void TestBattleState::Exit() {
    std::cout << "=== Battle Test Ended ===" << std::endl;
}

void TestBattleState::Update(float deltaTime) {
    UpdateVisuals();
    UpdateBattleInfo();

    // 전투 종료 체크
    if (!battleEnded) {
        auto result = battleSystem->GetResult();
        if (result != BattleSystem::BattleResult::Ongoing) {
            battleEnded = true;

            if (result == BattleSystem::BattleResult::PlayerWin) {
                battleSystem->ProcessVictoryRewards();
            }
        }
    }
}

void TestBattleState::HandleInput(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code) {
        case sf::Keyboard::Escape:
            std::cout << "Exiting battle test..." << std::endl;
            shouldExit = true;
            break;

        case sf::Keyboard::Num1:
            // Attack
            if (!battleEnded && battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {
                battleSystem->ExecutePlayerAction(attackAction.get());

                if (battleSystem->GetResult() == BattleSystem::BattleResult::Ongoing) {
                    battleSystem->EndTurn();
                    battleSystem->ExecuteEnemyTurn();
                    battleSystem->EndTurn();
                }
            }
            break;

        case sf::Keyboard::Num2:
            // Defend
            if (!battleEnded && battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {
                battleSystem->ExecutePlayerAction(defendAction.get());

                // 방어는 항상 성공하므로 적 턴 진행
                battleSystem->EndTurn();
                battleSystem->ExecuteEnemyTurn();

                // 적 턴 후 전투 종료 체크
                if (battleSystem->GetResult() == BattleSystem::BattleResult::Ongoing) {
                    battleSystem->EndTurn();
                }
            }
            break;

        case sf::Keyboard::Num3:
            // Flee
            if (!battleEnded && battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {
                // 도망 시도 전에 플래그 초기화
                fleeSuccess = false;

                battleSystem->ExecutePlayerAction(fleeAction.get());

                // 도망 결과를 BattleSystem에 전달! (중요!)
                battleSystem->SetFleeSuccessful(fleeSuccess);

                // 도망 성공 여부 확인
                auto result = battleSystem->CheckBattleEnd();

                if (result == BattleSystem::BattleResult::Fled) {
                    // 도망 성공
                    battleEnded = true;
                }
                else {
                    // 도망 실패 - 적 턴 진행
                    battleSystem->EndTurn();
                    battleSystem->ExecuteEnemyTurn();

                    // 적 턴 후 전투 종료 체크
                    if (battleSystem->GetResult() == BattleSystem::BattleResult::Ongoing) {
                        battleSystem->EndTurn();
                    }
                }
            }
            break;

        case sf::Keyboard::R:
            // Restart
            std::cout << "\n--- Restarting Battle ---" << std::endl;
            player->SetHP(player->GetMaxHP());
            player->SetActive(true);

            // 방어력 초기화 (방어 스택 방지)
            player->SetDefense(8);

            enemy = std::make_unique<Monster>(
                "Goblin Warrior", sf::Vector2f(600.0f, 200.0f),
                80, 15, 5, 3,
                50, 30,
                Monster::BehaviorType::Aggressive
            );
            enemy->SetColor(sf::Color(139, 69, 19));
            enemy->SetTarget(player.get());

            InitializeBattle();
            break;

        default:
            break;
        }
    }
}

void TestBattleState::UpdateVisuals() {
    // Player HP Bar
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

    // Enemy HP Bar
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

    // 죽었을 때 어둡게
    if (!player->IsAlive()) {
        playerVisual.setFillColor(sf::Color(50, 50, 50));
    }
    if (!enemy->IsAlive()) {
        enemyVisual.setFillColor(sf::Color(50, 50, 50));
    }
}

void TestBattleState::UpdateBattleInfo() {
    if (font.getInfo().family == "") return;

    std::stringstream ss;
    ss << "Turn: " << battleSystem->GetTurnCount() << "\n"
        << player->GetName() << " HP: " << player->GetHP() << "/" << player->GetMaxHP()
        << " | Gold: " << player->GetGold() << "\n"
        << enemy->GetName() << " HP: " << enemy->GetHP() << "/" << enemy->GetMaxHP();

    battleInfoText.setString(ss.str());

    // 턴 표시
    if (!battleEnded) {
        if (battleSystem->GetCurrentTurn() == BattleSystem::Turn::Player) {
            turnInfoText.setString(">>> YOUR TURN <<<");
            turnInfoText.setFillColor(sf::Color::Cyan);
        }
        else {
            turnInfoText.setString(">>> ENEMY TURN <<<");
            turnInfoText.setFillColor(sf::Color::Red);
        }
    }
    else {
        auto result = battleSystem->GetResult();
        if (result == BattleSystem::BattleResult::PlayerWin) {
            turnInfoText.setString("*** VICTORY! ***");
            turnInfoText.setFillColor(sf::Color::Green);
        }
        else if (result == BattleSystem::BattleResult::PlayerLose) {
            turnInfoText.setString("*** DEFEAT ***");
            turnInfoText.setFillColor(sf::Color::Red);
        }
        else if (result == BattleSystem::BattleResult::Fled) {
            turnInfoText.setString("*** ESCAPED ***");
            turnInfoText.setFillColor(sf::Color::Yellow);
        }
    }
}

void TestBattleState::Render(sf::RenderWindow& window) {
    // 캐릭터들
    window.draw(playerVisual);
    window.draw(enemyVisual);

    // HP 바
    window.draw(playerHPBarBg);
    window.draw(playerHPBar);
    window.draw(enemyHPBarBg);
    window.draw(enemyHPBar);

    // UI
    if (font.getInfo().family != "") {
        window.draw(instructionText);
        window.draw(battleInfoText);
        window.draw(turnInfoText);
    }
}