#include <iostream>
#include <ctime>
#include "Core/Game.h"
#include "../public/States/TestBattleState.h"
#include <memory>

int main() {

    // 랜덤 시드 초기화 (도망 확률 등에 사용)
    srand(static_cast<unsigned int>(time(nullptr)));

    try {
    
        std::cout << "=== Undertale Clone - Battle System Test ===" << std::endl;

        Game game;

        auto testState = std::make_unique<TestBattleState>();
        game.SetInitialState(std::move(testState));

        std::cout << "Starting battle test..." << std::endl;

        game.Run();

        std::cout << "=== Test Ended ===" << std::endl;

    }
    catch (const std::exception& e) {

        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    
    }

    return 0;
}