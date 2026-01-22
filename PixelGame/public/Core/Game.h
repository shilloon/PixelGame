#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include "GameStateManager.h"

/*
	게임의 핵심 루프 관리하는 클래스
*/

class Game {

private:

	sf::RenderWindow window;
	GameStateManager stateManager;
	sf::Clock clock;

	bool isRunning;

	void ProcessEvents();
	void Update(float deltaTime);
	void Render();

public:

	Game();
	~Game() = default;

	void Run();
	void Quit();

	// 초기 상태 설정
	void SetInitialState(std::unique_ptr<IGameState> state);

};