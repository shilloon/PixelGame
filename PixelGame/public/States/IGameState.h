#pragma once

#include <SFML/Graphics.hpp>

class GameStateManager;

/*
    모든 게임 상태의 기본이 될 인터페이스
*/

// ISP

class IGameState {

protected:

    bool shouldExit = false;
    GameStateManager* stateManager = nullptr;

public:

    virtual ~IGameState() = default;

    // 상태 진입 시 초기화
    virtual void Enter() = 0;

    // 상태 종료 시 정리
    virtual void Exit() = 0;

    // 매 프레임 업데이트
    virtual void Update(float deltaTime) = 0;

    // 이벤트 처리
    virtual void HandleInput(const sf::Event& event) = 0;

    // 화면 렌더링
    virtual void Render(sf::RenderWindow& window) = 0;

    // Getters
    bool ShouldExit() const { return shouldExit; }

    // StateManager 설정
    void SetStateManager(GameStateManager* manager) { stateManager = manager; }

};