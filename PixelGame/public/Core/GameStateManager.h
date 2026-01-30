#pragma once

#include <memory>
#include <stack>
#include "../States/IGameState.h"

/*
    상태 관리만 담당
*/

// SRP
class GameStateManager {


private:

    std::stack<std::unique_ptr<IGameState>> states;

public:

    GameStateManager() = default;
    ~GameStateManager() = default;

    // 새 상태 추가 
    void PushState(std::unique_ptr<IGameState> state);

    // 현재 상태 제거
    void PopState();

    // 현재 상태를 새 상태로 교체
    void ChangeState(std::unique_ptr<IGameState> state);

    // 현재 활성화된 상태 업데이트
    void Update(float deltaTime);

    // 현재 활성화된 상태 렌더링
    void Render(sf::RenderWindow& window);

    // 현재 활성화된 상태로 이벤트 전달
    void HandleInput(const sf::Event& event);

    // 상태가 있는지 확인
    bool IsEmpty() const;

    // 현재 상태가 종료를 원하는지 확인
    bool CurrentStateShouldExit() const;

};