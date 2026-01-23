#include "../public/States/TestCharacterState.h"
#include "../public/Utils/Constants.h"
#include <iostream>
#include <sstream>

// DummyCharacter 구현
TestCharacterState::DummyCharacter::DummyCharacter(
    const std::string& name, const sf::Vector2f& pos,
    int hp, int attack, int defense, const sf::Color& color,
    const sf::Font* sharedFont)  // 폰트를 받음
    : Character(name, pos, hp, attack, defense, 1),
    font(sharedFont) {  // 폰트 포인터 저장

    // 캐릭터 사각형
    shape.setSize(sf::Vector2f(80.0f, 80.0f));
    shape.setFillColor(color);
    shape.setPosition(pos);

    // HP 바 배경
    hpBarBg.setSize(sf::Vector2f(100.0f, 10.0f));
    hpBarBg.setFillColor(sf::Color(50, 50, 50));
    hpBarBg.setPosition(pos.x - 10.0f, pos.y - 20.0f);

    // HP 바
    hpBar.setSize(sf::Vector2f(100.0f, 10.0f));
    hpBar.setFillColor(sf::Color::Green);
    hpBar.setPosition(pos.x - 10.0f, pos.y - 20.0f);

    // 이름 텍스트 (폰트가 있을 경우에만)
    if (font && font->getInfo().family != "") {
        nameText.setFont(*font);
        nameText.setString(name);
        nameText.setCharacterSize(16);
        nameText.setFillColor(sf::Color::White);
        nameText.setPosition(pos.x - 10.0f, pos.y - 40.0f);

        // 스탯 텍스트
        statsText.setFont(*font);
        statsText.setCharacterSize(14);
        statsText.setFillColor(sf::Color::Yellow);
        statsText.setPosition(pos.x - 10.0f, pos.y + 85.0f);
    }

    UpdateVisuals();
}

void TestCharacterState::DummyCharacter::Update(float deltaTime) {
    // 테스트용이므로 특별한 업데이트 없음
}

void TestCharacterState::DummyCharacter::Render(sf::RenderWindow& window) {
    if (!IsAlive()) {
        shape.setFillColor(sf::Color(100, 100, 100));  // 회색으로 변경
    }

    window.draw(shape);
    window.draw(hpBarBg);
    window.draw(hpBar);

    // 폰트가 로드되었을 경우에만 텍스트 렌더링
    if (font && font->getInfo().family != "") {
        window.draw(nameText);
        window.draw(statsText);
    }
}

void TestCharacterState::DummyCharacter::UpdateVisuals() {
    // HP 바 업데이트
    float hpPercent = GetHPPercent();
    hpBar.setSize(sf::Vector2f(100.0f * hpPercent, 10.0f));

    // HP 바 색상 변경
    if (hpPercent > 0.6f) {
        hpBar.setFillColor(sf::Color::Green);
    }
    else if (hpPercent > 0.3f) {
        hpBar.setFillColor(sf::Color::Yellow);
    }
    else {
        hpBar.setFillColor(sf::Color::Red);
    }

    // 스탯 텍스트 업데이트 (폰트가 있을 경우에만)
    if (font && font->getInfo().family != "") {
        std::stringstream ss;
        ss << "Lv." << GetLevel() << " HP:" << GetHP() << "/" << GetMaxHP()
            << " ATK:" << GetAttack() << " DEF:" << GetDefense()
            << "\nEXP:" << GetExp() << "/" << GetExpForNextLevel();
        statsText.setString(ss.str());
    }
}

// TestCharacterState 구현
TestCharacterState::TestCharacterState() {
}

void TestCharacterState::CreateCharacters() {
    // 폰트 포인터를 전달 (폰트가 없어도 nullptr 체크로 안전)
    const sf::Font* fontPtr = (font.getInfo().family != "") ? &font : nullptr;

    testCharacter1 = std::make_unique<DummyCharacter>(
        "Hero", sf::Vector2f(150.0f, 250.0f), 100, 15, 5, sf::Color::Blue, fontPtr
    );

    testCharacter2 = std::make_unique<DummyCharacter>(
        "Enemy", sf::Vector2f(550.0f, 250.0f), 80, 12, 3, sf::Color::Red, fontPtr
    );
}

void TestCharacterState::Enter() {
    std::cout << "\n=== Character System Test ===" << std::endl;

    // 폰트 로드 (한 번만!)
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Warning: Could not load font. Running without text." << std::endl;
        std::cout << "Tip: Add 'arial.ttf' to your project folder or use system font path." << std::endl;
    }
    else {
        std::cout << "Font loaded successfully!" << std::endl;
    }

    // 캐릭터 생성
    CreateCharacters();

    // 안내 텍스트
    if (font.getInfo().family != "") {
        instructionText.setFont(font);
        instructionText.setString(
            "=== Character System Test ===\n\n"
            "1: Hero attacks Enemy\n"
            "2: Enemy attacks Hero\n"
            "3: Heal Hero (30 HP)\n"
            "4: Heal Enemy (30 HP)\n"
            "5: Hero gains 50 EXP\n"
            "6: Enemy gains 50 EXP\n"
            "R: Reset Characters\n"
            "ESC: Exit"
        );
        instructionText.setCharacterSize(18);
        instructionText.setFillColor(sf::Color::White);
        instructionText.setPosition(50.0f, 50.0f);

        // 결과 텍스트
        resultText.setFont(font);
        resultText.setCharacterSize(16);
        resultText.setFillColor(sf::Color::Cyan);
        resultText.setPosition(50.0f, 450.0f);

        lastActionResult = "Press number keys to test!";
        resultText.setString(lastActionResult);
    }

    std::cout << "Characters created!" << std::endl;
    std::cout << "Press number keys to test combat system" << std::endl;
}

void TestCharacterState::Exit() {
    std::cout << "=== Character Test Ended ===" << std::endl;
}

void TestCharacterState::Update(float deltaTime) {
    if (testCharacter1) {
        testCharacter1->Update(deltaTime);
        testCharacter1->UpdateVisuals();
    }
    if (testCharacter2) {
        testCharacter2->Update(deltaTime);
        testCharacter2->UpdateVisuals();
    }
}

void TestCharacterState::HandleInput(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        std::stringstream result;

        switch (event.key.code) {
        case sf::Keyboard::Escape:
            std::cout << "Exiting test..." << std::endl;
            shouldExit = true;
            break;

        case sf::Keyboard::Num1:
            if (testCharacter1->IsAlive() && testCharacter2->IsAlive()) {
                std::cout << "\n--- Hero attacks Enemy! ---" << std::endl;
                int damage = testCharacter1->CalculateDamage();
                testCharacter2->TakeDamage(damage);
                result << "Hero dealt " << damage << " damage to Enemy!";
            }
            else {
                result << "Cannot attack - someone is dead!";
            }
            break;

        case sf::Keyboard::Num2:
            if (testCharacter1->IsAlive() && testCharacter2->IsAlive()) {
                std::cout << "\n--- Enemy attacks Hero! ---" << std::endl;
                int damage = testCharacter2->CalculateDamage();
                testCharacter1->TakeDamage(damage);
                result << "Enemy dealt " << damage << " damage to Hero!";
            }
            else {
                result << "Cannot attack - someone is dead!";
            }
            break;

        case sf::Keyboard::Num3:
            std::cout << "\n--- Healing Hero ---" << std::endl;
            testCharacter1->Heal(30);
            testCharacter1->SetActive(true);  // 부활 허용
            result << "Hero healed 30 HP!";
            break;

        case sf::Keyboard::Num4:
            std::cout << "\n--- Healing Enemy ---" << std::endl;
            testCharacter2->Heal(30);
            testCharacter2->SetActive(true);  // 부활 허용
            result << "Enemy healed 30 HP!";
            break;

        case sf::Keyboard::Num5:
            std::cout << "\n--- Hero gains EXP ---" << std::endl;
            testCharacter1->GainExp(50);
            result << "Hero gained 50 EXP!";
            break;

        case sf::Keyboard::Num6:
            std::cout << "\n--- Enemy gains EXP ---" << std::endl;
            testCharacter2->GainExp(50);
            result << "Enemy gained 50 EXP!";
            break;

        case sf::Keyboard::R:
            std::cout << "\n--- Resetting characters ---" << std::endl;
            CreateCharacters();  // 헬퍼 함수 사용 (폰트 재로드 없음!)
            result << "Characters reset!";
            break;

        default:
            break;
        }

        if (!result.str().empty()) {
            lastActionResult = result.str();
            if (font.getInfo().family != "") {
                resultText.setString(lastActionResult);
            }
        }
    }
}

void TestCharacterState::Render(sf::RenderWindow& window) {
    if (testCharacter1) {
        testCharacter1->Render(window);
    }
    if (testCharacter2) {
        testCharacter2->Render(window);
    }

    if (font.getInfo().family != "") {
        window.draw(instructionText);
        window.draw(resultText);
    }
}