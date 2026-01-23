#include <iostream>
#include "Core/Game.h"
#include "States/TestPlayerState.h"  // º¯°æ!
#include <memory>

int main() {
    try {
        std::cout << "=== Undertale Clone - Player Test ===" << std::endl;

        Game game;

        auto testState = std::make_unique<TestPlayerState>();
        game.SetInitialState(std::move(testState));

        std::cout << "Starting player test..." << std::endl;

        game.Run();

        std::cout << "=== Test Ended ===" << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}