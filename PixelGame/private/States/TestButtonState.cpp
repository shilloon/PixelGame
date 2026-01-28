#include "../public/States/TestButtonState.h"
#include "../public/Utils/Constants.h"
#include <iostream>

TestButtonState::TestButtonState()
    : currentMousePos(0, 0) {
}

void TestButtonState::Enter() {
    std::cout << "\n=== Button UI Test ===" << std::endl;

    // 폰트 로드
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Warning: Could not load font. Buttons will still work but without text." << std::endl;
    }
    else {
        std::cout << "Font loaded successfully!" << std::endl;
    }

    // 버튼 4개 생성 (공격, 방어, 아이템, 도망)
    auto attackBtn = std::make_unique<Button>(
        sf::Vector2f(50.0f, 400.0f),
        sf::Vector2f(150.0f, 60.0f),
        "ATTACK",
        font.getInfo().family != "" ? &font : nullptr
    );
    attackBtn->SetOnClick([this]() {
        lastMessage = "You chose ATTACK!";
        std::cout << lastMessage << std::endl;
        });
    attackBtn->SetColors(
        sf::Color(100, 50, 50),   // normal - 빨간색 계열
        sf::Color(150, 70, 70),   // hover
        sf::Color(80, 40, 40),    // pressed
        sf::Color(50, 30, 30)     // disabled
    );
    buttons.push_back(std::move(attackBtn));

    auto defendBtn = std::make_unique<Button>(
        sf::Vector2f(220.0f, 400.0f),
        sf::Vector2f(150.0f, 60.0f),
        "DEFEND",
        font.getInfo().family != "" ? &font : nullptr
    );
    defendBtn->SetOnClick([this]() {
        lastMessage = "You chose DEFEND!";
        std::cout << lastMessage << std::endl;
        });
    defendBtn->SetColors(
        sf::Color(50, 50, 100),   // normal - 파란색 계열
        sf::Color(70, 70, 150),   // hover
        sf::Color(40, 40, 80),    // pressed
        sf::Color(30, 30, 50)     // disabled
    );
    buttons.push_back(std::move(defendBtn));

    auto itemBtn = std::make_unique<Button>(
        sf::Vector2f(390.0f, 400.0f),
        sf::Vector2f(150.0f, 60.0f),
        "ITEM",
        font.getInfo().family != "" ? &font : nullptr
    );
    itemBtn->SetOnClick([this]() {
        lastMessage = "You chose ITEM!";
        std::cout << lastMessage << std::endl;
        });
    itemBtn->SetColors(
        sf::Color(50, 100, 50),   // normal - 초록색 계열
        sf::Color(70, 150, 70),   // hover
        sf::Color(40, 80, 40),    // pressed
        sf::Color(30, 50, 30)     // disabled
    );
    // 아이템 버튼은 비활성화 (아직 아이템 없음)
    itemBtn->SetEnabled(false);
    buttons.push_back(std::move(itemBtn));

    auto fleeBtn = std::make_unique<Button>(
        sf::Vector2f(560.0f, 400.0f),
        sf::Vector2f(150.0f, 60.0f),
        "FLEE",
        font.getInfo().family != "" ? &font : nullptr
    );
    fleeBtn->SetOnClick([this]() {
        lastMessage = "You chose FLEE!";
        std::cout << lastMessage << std::endl;
        });
    fleeBtn->SetColors(
        sf::Color(100, 100, 50),  // normal - 노란색 계열
        sf::Color(150, 150, 70),  // hover
        sf::Color(80, 80, 40),    // pressed
        sf::Color(50, 50, 30)     // disabled
    );
    buttons.push_back(std::move(fleeBtn));

    // 메시지 텍스트
    if (font.getInfo().family != "") {
        messageText.setFont(font);
        messageText.setCharacterSize(24);
        messageText.setFillColor(sf::Color::Yellow);
        messageText.setPosition(50.0f, 300.0f);
    }
    lastMessage = "Click a button!";

    std::cout << "Button test initialized! " << buttons.size() << " buttons created." << std::endl;
    std::cout << "Move mouse over buttons and click!" << std::endl;
}

void TestButtonState::Exit() {
    std::cout << "=== Button Test Ended ===" << std::endl;
}

void TestButtonState::Update(float deltaTime) {
    // 모든 버튼 업데이트 (마우스 위치는 HandleInput에서 업데이트됨)
    for (auto& button : buttons) {
        button->Update(currentMousePos);
    }

    if (font.getInfo().family != "") {
        messageText.setString(lastMessage);
    }
}

void TestButtonState::HandleInput(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            std::cout << "Exiting test..." << std::endl;
            shouldExit = true;
        }
    }

    // 마우스 움직임 감지
    if (event.type == sf::Event::MouseMoved) {
        currentMousePos.x = event.mouseMove.x;
        currentMousePos.y = event.mouseMove.y;
    }

    // 마우스 클릭 처리
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);

            for (auto& button : buttons) {
                if (button->HandleClick(mousePos)) {
                    break;
                }
            }
        }
    }

    // 마우스 버튼 릴리즈 처리
    if (event.type == sf::Event::MouseButtonReleased) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            // 모든 버튼의 pressed 상태 해제
            for (auto& button : buttons) {
                button->HandleRelease();
            }
        }
    }
}

void TestButtonState::Render(sf::RenderWindow& window) {
    // 버튼 렌더링
    for (auto& button : buttons) {
        button->Render(window);
    }

    // 메시지
    if (font.getInfo().family != "") {
        window.draw(messageText);

        // ESC 안내
        sf::Text escText;
        escText.setFont(font);
        escText.setString("Press ESC to exit | Move mouse over buttons and click!");
        escText.setCharacterSize(16);
        escText.setFillColor(sf::Color::White);
        escText.setPosition(10.0f, 10.0f);
        window.draw(escText);
    }

    // 디버그: 마우스 위치 표시
    sf::CircleShape cursor(5.0f);
    cursor.setFillColor(sf::Color::Red);
    cursor.setPosition(static_cast<float>(currentMousePos.x) - 5.0f,
        static_cast<float>(currentMousePos.y) - 5.0f);
    window.draw(cursor);
}