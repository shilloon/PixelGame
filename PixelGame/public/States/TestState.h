#pragma once

#include "IGameState.h"
#include <SFML/Graphics.hpp>

class TestState : public IGameState {

private:

    sf::Font font;
    sf::Text titleText;
    sf::Text instructionText;
    sf::RectangleShape playerRect;
    sf::Vector2f playerPos;

    float moveSpeed;

public:

    TestState();
    ~TestState() override = default;

    void Enter() override;
    void Exit() override;
    void Update(float deltaTime) override;
    void HandleInput(const sf::Event& event) override;
    void Render(sf::RenderWindow& window) override;

};