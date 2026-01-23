#include "../public/States/TestPlayerState.h"
#include "../public/Utils/Constants.h"
#include <iostream>
#include <sstream>

TestPlayerState::TestPlayerState() {
}

void TestPlayerState::Enter() {
    std::cout << "\n=== Player System Test ===" << std::endl;

    // 플레이어 생성
    player = std::make_unique<Player>("TestHero",
        sf::Vector2f(Constants::WINDOW_WIDTH / 2.0f,
            Constants::WINDOW_HEIGHT / 2.0f));

    // 경계선 (화면 가장자리)
    boundary.setSize(sf::Vector2f(Constants::WINDOW_WIDTH - 40.0f,
        Constants::WINDOW_HEIGHT - 40.0f));
    boundary.setPosition(20.0f, 20.0f);
    boundary.setFillColor(sf::Color::Transparent);
    boundary.setOutlineColor(sf::Color::Yellow);
    boundary.setOutlineThickness(3.0f);

    // 폰트 로드
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Warning: Could not load font" << std::endl;
    }

    // 안내 텍스트
    if (font.getInfo().family != "") {
        instructionText.setFont(font);
        instructionText.setString(
            "=== Player Test ===\n"
            "WASD or Arrow Keys: Move\n"
            "G: Add 100 Gold\n"
            "H: Use Healing Potion (costs 50 gold, +30 HP)\n"
            "T: Take 20 damage\n"
            "L: Gain 100 EXP\n"
            "ESC: Exit"
        );
        instructionText.setCharacterSize(16);
        instructionText.setFillColor(sf::Color::White);
        instructionText.setPosition(10.0f, 10.0f);

        // 정보 텍스트
        infoText.setFont(font);
        infoText.setCharacterSize(18);
        infoText.setFillColor(sf::Color::Green);
        infoText.setPosition(10.0f, 500.0f);
    }

    std::cout << "Player created! Use WASD or Arrow keys to move." << std::endl;
}

void TestPlayerState::Exit() {
    std::cout << "=== Player Test Ended ===" << std::endl;
}

void TestPlayerState::Update(float deltaTime) {
    if (player) {
        player->Update(deltaTime);

        // 화면 경계 체크
        sf::Vector2f pos = player->GetPosition();
        bool outOfBounds = false;

        if (pos.x < 36.0f) {
            pos.x = 36.0f;
            outOfBounds = true;
        }
        if (pos.x > Constants::WINDOW_WIDTH - 36.0f) {
            pos.x = Constants::WINDOW_WIDTH - 36.0f;
            outOfBounds = true;
        }
        if (pos.y < 36.0f) {
            pos.y = 36.0f;
            outOfBounds = true;
        }
        if (pos.y > Constants::WINDOW_HEIGHT - 36.0f) {
            pos.y = Constants::WINDOW_HEIGHT - 36.0f;
            outOfBounds = true;
        }

        if (outOfBounds) {
            player->SetPosition(pos);
            player->SetVelocity(sf::Vector2f(0.0f, 0.0f));
        }

        UpdateInfoText();
    }
}

void TestPlayerState::HandleInput(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code) {
        case sf::Keyboard::Escape:
            std::cout << "Exiting player test..." << std::endl;
            shouldExit = true;
            break;

        case sf::Keyboard::G:
            std::cout << "\n--- Adding gold ---" << std::endl;
            player->AddGold(100);
            break;

        case sf::Keyboard::H:
            std::cout << "\n--- Using Healing Potion ---" << std::endl;
            if (player->SpendGold(50)) {
                player->Heal(30);
            }
            break;

        case sf::Keyboard::T:
            std::cout << "\n--- Taking damage ---" << std::endl;
            player->TakeDamage(20);
            break;

        case sf::Keyboard::L:
            std::cout << "\n--- Gaining EXP ---" << std::endl;
            player->GainExp(100);
            break;

        default:
            break;
        }
    }
}

void TestPlayerState::UpdateInfoText() {
    if (font.getInfo().family != "" && player) {
        std::stringstream ss;
        ss << player->GetName() << " - Lv." << player->GetLevel() << "\n"
            << "HP: " << player->GetHP() << "/" << player->GetMaxHP() << " | "
            << "ATK: " << player->GetAttack() << " | "
            << "DEF: " << player->GetDefense() << "\n"
            << "EXP: " << player->GetExp() << "/" << player->GetExpForNextLevel() << " | "
            << "Gold: " << player->GetGold() << "\n"
            << "Pos: (" << static_cast<int>(player->GetPosition().x) << ", "
            << static_cast<int>(player->GetPosition().y) << ")";

        infoText.setString(ss.str());
    }
}

void TestPlayerState::Render(sf::RenderWindow& window) {
    // 경계선
    window.draw(boundary);

    // 플레이어
    if (player) {
        player->Render(window);
    }

    // UI
    if (font.getInfo().family != "") {
        window.draw(instructionText);
        window.draw(infoText);
    }
}