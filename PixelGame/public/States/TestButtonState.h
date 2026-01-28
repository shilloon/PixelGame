#pragma once

#include "IGameState.h"
#include "../Battle/UI/Button.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class TestButtonState : public IGameState {

private:

    sf::Font font;

    std::vector<std::unique_ptr<Button>> buttons;

    sf::Text messageText;
    std::string lastMessage;

    // 마우스 위치 저장
    sf::Vector2i currentMousePos;

public:

    TestButtonState();
    ~TestButtonState() override = default;

    void Enter() override;
    void Exit() override;
    void Update(float deltaTime) override;
    void HandleInput(const sf::Event& event) override;
    void Render(sf::RenderWindow& window) override;

};