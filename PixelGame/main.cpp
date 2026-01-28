#include <iostream>
#include <ctime>
#include "Core/Game.h"
#include "States/BattleState.h"
#include "Entities/Player.h"
#include "Entities/Monster.h"
#include <memory>

int main() {
    // 랜덤 시드 초기화
    srand(static_cast<unsigned int>(time(nullptr)));

    try {
        std::cout << "=== Undertale Clone - Battle State Test ===" << std::endl;

        Game game;

        // 플레이어 생성    
        auto player = std::make_unique<Player>("Hero", sf::Vector2f(0.0f, 0.0f));
        player->SetLevel(5);
        player->SetHP(100);
        player->SetMaxHP(100);
        player->SetAttack(20);
        player->SetDefense(8);

        // 적 생성
        auto enemy = std::make_unique<Monster>(
            "Goblin Warrior", sf::Vector2f(0.0f, 0.0f),
            80, 15, 5, 3,
            50, 30,
            Monster::BehaviorType::Aggressive
        );
        enemy->SetColor(sf::Color(139, 69, 19));

        // BattleState 생성
        auto battleState = std::make_unique<BattleState>(player.get(), std::move(enemy));
        game.SetInitialState(std::move(battleState));

        std::cout << "Starting battle..." << std::endl;

        game.Run();

        std::cout << "\n=== Battle Ended ===" << std::endl;
        std::cout << "Final Player Stats:" << std::endl;
        std::cout << "  HP: " << player->GetHP() << "/" << player->GetMaxHP() << std::endl;
        std::cout << "  Level: " << player->GetLevel() << std::endl;
        std::cout << "  Gold: " << player->GetGold() << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}