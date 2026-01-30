#include "Core/GameStateManager.h"

void GameStateManager::PushState(std::unique_ptr<IGameState> state)
{

	if (state) {

		state->SetStateManager(this);
		state->Enter();
		states.push(std::move(state));

	}

}

void GameStateManager::PopState()
{

	if (!states.empty()) {

		states.top()->Exit();
		states.pop();

	}

}

void GameStateManager::ChangeState(std::unique_ptr<IGameState> state)
{

	if (!states.empty()) {

		states.top()->Exit();
		states.pop();

	}

	PushState(std::move(state));

}

void GameStateManager::Update(float deltaTime)
{

	if (CurrentStateShouldExit()) {

		PopState();

	}

	if (!states.empty()) {

		states.top()->Update(deltaTime);

	}

}

void GameStateManager::Render(sf::RenderWindow& window)
{

	if (!states.empty()) {

		states.top()->Render(window);

	}

}

void GameStateManager::HandleInput(const sf::Event& event)
{

	if (!states.empty()) {

		states.top()->HandleInput(event);

	}

}

bool GameStateManager::IsEmpty() const
{
	return states.empty();
}

bool GameStateManager::CurrentStateShouldExit() const
{
	
	if (!states.empty()) {

		return states.top()->ShouldExit();

	}

	return false;

}

