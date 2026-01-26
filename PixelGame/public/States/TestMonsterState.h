#pragma once

#include "IGameState.h"
#include "../Entities/Player.h"
#include "../Entities/Monster.h"
#include "../Entities/Boss.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class TestMonsterState : public IGameState {

private:
    
    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Monster>> monsters;
    std::unique_ptr<Boss> boss;

    sf::Font font;
    sf::Text instructionText;
    sf::Text infoText;

    bool bossMode;

    void CreateMonsters();
    void CreateBoss();
    void UpdateInfoText();

public:
    
    TestMonsterState();
    ~TestMonsterState() override = default;

    void Enter() override;
    void Exit() override;
    void Update(float deltaTime) override;
    void HandleInput(const sf::Event& event) override;
    void Render(sf::RenderWindow& window) override;

};