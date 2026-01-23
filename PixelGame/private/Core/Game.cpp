#include "Core/Game.h"
#include "Utils/Constants.h"

Game::Game()
	:window(sf::VideoMode(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT), Constants::WINDOW_TITLE), isRunning(true)
{

	window.setFramerateLimit(Constants::FPS_LIMIT);

}

void Game::ProcessEvents()
{

	sf::Event event;
	while (window.pollEvent(event)) {

		if (event.type == sf::Event::Closed()) {

			isRunning = false;
			window.close();

		}

		stateManager.HandleInput(event);

	}

}

void Game::Update(float deltaTime)
{

	stateManager.Update(deltaTime);

	if (stateManager.IsEmpty()) {

		Quit();

	}

}

void Game::Render()
{

	window.clear(sf::Color::Black);
	stateManager.Render(window);
	window.display();

}

void Game::Run()
{

	while (isRunning && window.isOpen()) {

		float deltaTime = clock.restart().asSeconds();

		ProcessEvents();
		Update(deltaTime);
		Render();

	}

}

void Game::Quit()
{

	isRunning = false;
	window.close();

}

void Game::SetInitialState(std::unique_ptr<IGameState> state)
{

	stateManager.PushState(std::move(state));

}

