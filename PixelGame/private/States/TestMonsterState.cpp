#include "../public/States/TestMonsterState.h"
#include "../public/Utils/Constants.h"
#include <iostream>
#include <sstream>

TestMonsterState::TestMonsterState()
    : bossMode(false) {
}

void TestMonsterState::Enter() {
    std::cout << "\n=== Monster & Boss System Test ===" << std::endl;

    // 플레이어 생성
    player = std::make_unique<Player>("Hero",
        sf::Vector2f(Constants::WINDOW_WIDTH / 2.0f,
            Constants::WINDOW_HEIGHT - 100.0f));

    // 일반 몬스터들 생성
    CreateMonsters();

    // 폰트 로드
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Warning: Could not load font" << std::endl;
    }

    // 안내 텍스트
    if (font.getInfo().family != "") {
        instructionText.setFont(font);
        instructionText.setString(
            "=== Monster & Boss Test ===\n"
            "1: Player attacks closest monster\n"
            "2: Monsters attack (AI)\n"
            "3: Heal Player (50 HP)\n"
            "4: Player gains 50 EXP\n"
            "B: Toggle Boss Mode\n"
            "R: Reset\n"
            "ESC: Exit"
        );
        instructionText.setCharacterSize(16);
        instructionText.setFillColor(sf::Color::White);
        instructionText.setPosition(10.0f, 10.0f);

        // 정보 텍스트
        infoText.setFont(font);
        infoText.setCharacterSize(16);
        infoText.setFillColor(sf::Color::Cyan);
        infoText.setPosition(10.0f, 500.0f);
    }

    std::cout << "Test initialized!" << std::endl;
    std::cout << "Press number keys to test" << std::endl;
}

void TestMonsterState::CreateMonsters() {
    monsters.clear();

    // 3마리의 다른 몬스터 생성
    auto slime = std::make_unique<Monster>(
        "Slime", sf::Vector2f(150.0f, 150.0f),
        50, 8, 2, 1, 10, 5,
        Monster::BehaviorType::Aggressive
    );
    slime->SetColor(sf::Color::Green);
    slime->SetTarget(player.get());
    monsters.push_back(std::move(slime));

    auto goblin = std::make_unique<Monster>(
        "Goblin", sf::Vector2f(400.0f, 150.0f),
        70, 12, 5, 2, 20, 10,
        Monster::BehaviorType::Aggressive
    );
    goblin->SetColor(sf::Color(139, 69, 19));  // Brown
    goblin->SetTarget(player.get());
    monsters.push_back(std::move(goblin));

    auto bat = std::make_unique<Monster>(
        "Bat", sf::Vector2f(650.0f, 150.0f),
        40, 15, 3, 2, 15, 8,
        Monster::BehaviorType::Aggressive
    );
    bat->SetColor(sf::Color(64, 64, 64));  // Dark gray
    bat->SetTarget(player.get());
    monsters.push_back(std::move(bat));

    std::cout << "Created " << monsters.size() << " monsters!" << std::endl;
}

void TestMonsterState::CreateBoss() {
    boss = std::make_unique<Boss>(
        "Shadow Dragon", "The Destroyer",
        sf::Vector2f(Constants::WINDOW_WIDTH / 2.0f, 200.0f),
        300, 25, 15, 10,
        500, 200
    );
    boss->SetTarget(player.get());
    boss->OnEncounter();
}

void TestMonsterState::Exit() {
    std::cout << "=== Monster Test Ended ===" << std::endl;
}

void TestMonsterState::Update(float deltaTime) {
    if (player) {
        player->Update(deltaTime);
    }

    // 몬스터 업데이트
    if (!bossMode) {
        for (auto& monster : monsters) {
            if (monster && monster->IsAlive()) {
                monster->Update(deltaTime);
            }
        }
    }
    else {
        if (boss && boss->IsAlive()) {
            boss->Update(deltaTime);
        }
    }

    UpdateInfoText();
}

void TestMonsterState::HandleInput(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code) {
        case sf::Keyboard::Escape:
            std::cout << "Exiting test..." << std::endl;
            shouldExit = true;
            break;

        case sf::Keyboard::Num1: {
            // 플레이어가 가장 가까운 살아있는 몬스터 공격
            std::cout << "\n--- Player attacks! ---" << std::endl;

            if (!bossMode) {
                Monster* closestMonster = nullptr;
                float closestDist = 999999.0f;

                for (auto& monster : monsters) {
                    if (monster && monster->IsAlive()) {
                        float dist = std::abs(player->GetPosition().x - monster->GetPosition().x);
                        if (dist < closestDist) {
                            closestDist = dist;
                            closestMonster = monster.get();
                        }
                    }
                }

                if (closestMonster) {
                    int damage = player->CalculateDamage();
                    closestMonster->TakeDamage(damage);

                    // 몬스터가 죽었으면 보상
                    if (!closestMonster->IsAlive()) {
                        player->GainExp(closestMonster->GetExpReward());
                        player->AddGold(closestMonster->GetGoldReward());
                    }
                }
                else {
                    std::cout << "No monsters alive!" << std::endl;
                }
            }
            else if (boss && boss->IsAlive()) {
                int damage = player->CalculateDamage();
                boss->TakeDamage(damage);

                if (!boss->IsAlive()) {
                    player->GainExp(boss->GetExpReward());
                    player->AddGold(boss->GetGoldReward());
                }
            }
            break;
        }

        case sf::Keyboard::Num2:
            // 몬스터들이 AI로 공격
            std::cout << "\n--- Monster AI Turn ---" << std::endl;

            if (!bossMode) {
                for (auto& monster : monsters) {
                    if (monster && monster->IsAlive() && player->IsAlive()) {
                        monster->AttackTarget();
                    }
                }
            }
            else if (boss && boss->IsAlive() && player->IsAlive()) {
                boss->AttackTarget();
            }
            break;

        case sf::Keyboard::Num3:
            std::cout << "\n--- Healing Player ---" << std::endl;
            player->Heal(50);
            break;

        case sf::Keyboard::Num4:
            std::cout << "\n--- Player gains EXP ---" << std::endl;
            player->GainExp(50);
            break;

        case sf::Keyboard::B:
            bossMode = !bossMode;

            if (bossMode) {
                std::cout << "\n=== SWITCHING TO BOSS MODE ===" << std::endl;
                CreateBoss();
            }
            else {
                std::cout << "\n=== SWITCHING TO NORMAL MODE ===" << std::endl;
                boss.reset();
            }
            break;

        case sf::Keyboard::R:
            std::cout << "\n--- Resetting ---" << std::endl;
            player = std::make_unique<Player>("Hero",
                sf::Vector2f(Constants::WINDOW_WIDTH / 2.0f,
                    Constants::WINDOW_HEIGHT - 100.0f));
            if (bossMode) {
                CreateBoss();
            }
            else {
                CreateMonsters();
            }
            break;

        default:
            break;
        }
    }
}

void TestMonsterState::UpdateInfoText() {
    if (font.getInfo().family != "" && player) {
        std::stringstream ss;
        ss << "=== PLAYER ===\n"
            << player->GetName() << " Lv." << player->GetLevel() << " | "
            << "HP: " << player->GetHP() << "/" << player->GetMaxHP() << " | "
            << "Gold: " << player->GetGold() << "\n\n";

        if (!bossMode) {
            ss << "=== MONSTERS ===\n";
            int aliveCount = 0;
            for (size_t i = 0; i < monsters.size(); ++i) {
                if (monsters[i]) {
                    if (monsters[i]->IsAlive()) {
                        ss << monsters[i]->GetName() << " Lv." << monsters[i]->GetLevel()
                            << " HP:" << monsters[i]->GetHP() << "/" << monsters[i]->GetMaxHP() << "\n";
                        aliveCount++;
                    }
                }
            }
            if (aliveCount == 0) {
                ss << "All monsters defeated!\n";
            }
        }
        else if (boss) {
            ss << "=== BOSS ===\n";
            if (boss->IsAlive()) {
                ss << boss->GetName() << " " << boss->GetTitle() << "\n"
                    << "Phase " << boss->GetPhase() << " | Lv." << boss->GetLevel() << "\n"
                    << "HP: " << boss->GetHP() << "/" << boss->GetMaxHP();
            }
            else {
                ss << "Boss defeated!";
            }
        }

        infoText.setString(ss.str());
    }
}

void TestMonsterState::Render(sf::RenderWindow& window) {
    // 플레이어
    if (player) {
        player->Render(window);
    }

    // 몬스터들 또는 보스
    if (!bossMode) {
        for (auto& monster : monsters) {
            if (monster) {
                monster->Render(window);
            }
        }
    }
    else if (boss) {
        boss->Render(window);
    }

    // UI
    if (font.getInfo().family != "") {
        window.draw(instructionText);
        window.draw(infoText);
    }
}