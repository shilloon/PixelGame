#include <iostream>
#include <ctime>
#include "Core/Game.h"
#include "States/ExplorationState.h"
#include "Entities/Player.h"
#include "Map/Maps/RuinsMap.h"
#include <memory>

int main() {

    // 랜덤 시드 초기화
    srand(static_cast<unsigned int>(time(nullptr)));

    try {
        std::cout << "=== Undertale Clone - Exploration Test ===" << std::endl;

        Game game;

        // 플레이어 생성
        auto player = std::make_shared<Player>("Frisk", sf::Vector2f(0.0f, 0.0f));
        player->SetLevel(5);
        player->SetHP(100);
        player->SetMaxHP(100);
        player->SetAttack(20);
        player->SetDefense(8);

        // 맵 생성
        auto startMap = std::make_unique<RuinsMap>();

        // ExplorationState 생성
        auto explorationState = std::make_unique<ExplorationState>(player, std::move(startMap));
        game.SetInitialState(std::move(explorationState));

        std::cout << "\n=== Map Transition Guide ===" << std::endl;
        std::cout << "1. Start at Ruins" << std::endl;
        std::cout << "2. Walk to bottom center (brown door) -> Snowdin Forest" << std::endl;
        std::cout << "3. Walk to bottom center (brown door) -> Snowdin Town" << std::endl;
        std::cout << "4. Walk to bottom center (brown door) -> Waterfall" << std::endl;
        std::cout << "5. Green tiles = Monster encounters!" << std::endl;
        std::cout << "6. Snowdin Town = Safe zone (no monsters)" << std::endl;
        std::cout << "\nStarting game..." << std::endl;

        game.Run();

        std::cout << "\n=== Exploration Ended ===" << std::endl;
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