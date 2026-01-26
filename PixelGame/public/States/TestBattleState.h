#pragma once

#include "IGameState.h"
#include "../Entities/Player.h"
#include "../Entities/Monster.h"
#include "../Battle/BattleSystem.h"
#include "../Battle/Actions/AttackAction.h"
#include "../Battle/Actions/DefendAction.h"
#include "../Battle/Actions/FleeAction.h"
#include <SFML/Graphics.hpp>
#include <memory>

class TestBattleState : public IGameState {

private:

    std::unique_ptr<Player> player;
    std::unique_ptr<Monster> enemy;
    std::unique_ptr<BattleSystem> battleSystem;

    // Actions
    std::unique_ptr<AttackAction> attackAction;
    std::unique_ptr<DefendAction> defendAction;
    std::unique_ptr<FleeAction> fleeAction;

    bool fleeSuccess;
    bool battleEnded;

    sf::Font font;
    sf::Text instructionText;
    sf::Text battleInfoText;
    sf::Text turnInfoText;

    // ∫Ò¡÷æÛ
    sf::RectangleShape playerVisual;
    sf::RectangleShape enemyVisual;
    sf::RectangleShape playerHPBar;
    sf::RectangleShape playerHPBarBg;
    sf::RectangleShape enemyHPBar;
    sf::RectangleShape enemyHPBarBg;

    void InitializeBattle();
    void UpdateVisuals();
    void UpdateBattleInfo();

public:

    TestBattleState();
    ~TestBattleState() override = default;

    void Enter() override;
    void Exit() override;
    void Update(float deltaTime) override;
    void HandleInput(const sf::Event& event) override;
    void Render(sf::RenderWindow& window) override;

};