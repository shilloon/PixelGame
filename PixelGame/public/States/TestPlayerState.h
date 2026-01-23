#pragma once

#include "IGameState.h"
#include "../Entities/Player.h"
#include <SFML/Graphics.hpp>
#include <memory>

class TestPlayerState : public IGameState {
private:
    std::unique_ptr<Player> player;

    sf::Font font;
    sf::Text infoText;
    sf::Text instructionText;

    // 화면 경계
    sf::RectangleShape boundary;

    void UpdateInfoText();

public:
    TestPlayerState();
    ~TestPlayerState() override = default;

    void Enter() override;
    void Exit() override;
    void Update(float deltaTime) override;
    void HandleInput(const sf::Event& event) override;
    void Render(sf::RenderWindow& window) override;
};