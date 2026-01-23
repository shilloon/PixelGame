#include "../public/States/TestState.h"
#include "../public/Utils/Constants.h"
#include <iostream>

TestState::TestState()
    : playerPos(400.0f, 300.0f),moveSpeed(200.0f) 
{
    // 플레이어 사각형 설정
    playerRect.setSize(sf::Vector2f(32.0f, 32.0f));
    playerRect.setFillColor(sf::Color::Green);
    playerRect.setOrigin(16.0f, 16.0f);

}

void TestState::Enter() {

    std::cout << "TestState Entered!" << std::endl;

    // 폰트 로드 시도 (실패해도 계속 진행)
    if (!font.loadFromFile("arial.ttf")) {

        std::cout << "Warning: Could not load font. Text will not be displayed." << std::endl;
        
    }

    // 타이틀 텍스트
    titleText.setFont(font);
    titleText.setString("Undertale Clone - Test State");
    titleText.setCharacterSize(30);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(50.0f, 50.0f);

    // 안내 텍스트
    instructionText.setFont(font);
    instructionText.setString("Arrow Keys: Move\nESC: Quit");
    instructionText.setCharacterSize(20);
    instructionText.setFillColor(sf::Color::Yellow);
    instructionText.setPosition(50.0f, 500.0f);
}

void TestState::Exit() {

    std::cout << "TestState Exited!" << std::endl;

}

void TestState::Update(float deltaTime) {

    // 방향키로 플레이어 이동
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        playerPos.x -= moveSpeed * deltaTime;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        playerPos.x += moveSpeed * deltaTime;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        playerPos.y -= moveSpeed * deltaTime;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
        playerPos.y += moveSpeed * deltaTime;
    }

    // 화면 경계 체크
    if (playerPos.x < 16.0f) playerPos.x = 16.0f;
    if (playerPos.x > Constants::WINDOW_WIDTH - 16.0f)
        playerPos.x = Constants::WINDOW_WIDTH - 16.0f;
    if (playerPos.y < 16.0f) playerPos.y = 16.0f;
    if (playerPos.y > Constants::WINDOW_HEIGHT - 16.0f)
        playerPos.y = Constants::WINDOW_HEIGHT - 16.0f;

    playerRect.setPosition(playerPos);

}

void TestState::HandleInput(const sf::Event& event) {
    
    if (event.type == sf::Event::KeyPressed) {
        
        if (event.key.code == sf::Keyboard::Escape) {
        
            std::cout << "ESC pressed - Requesting exit..." << std::endl;
            shouldExit = true;  // 플래그 설정
        
        }
    
    }
}

void TestState::Render(sf::RenderWindow& window) {

    // 텍스트 렌더링 (폰트가 로드되었을 경우)
    if (font.getInfo().family != "") {
    
        window.draw(titleText);
        window.draw(instructionText);
    
    }

    // 플레이어 렌더링
    window.draw(playerRect);

}