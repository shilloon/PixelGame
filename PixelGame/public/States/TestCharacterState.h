#pragma once
#include "IGameState.h"
#include "../Entities/Character.h"
#include <SFML/Graphics.hpp>
#include <memory>

class TestCharacterState : public IGameState {
private:
    // 테스트용 더미 캐릭터 클래스
    class DummyCharacter : public Character {
    private:
        sf::RectangleShape shape;
        sf::RectangleShape hpBar;
        sf::RectangleShape hpBarBg;
        sf::Text nameText;
        sf::Text statsText;
        const sf::Font* font;  // 포인터로 변경! (참조 받음)

    public:
        DummyCharacter(const std::string& name, const sf::Vector2f& pos,
            int hp, int attack, int defense, const sf::Color& color,
            const sf::Font* sharedFont);  // 폰트를 인자로 받음

        void Update(float deltaTime) override;
        void Render(sf::RenderWindow& window) override;
        void UpdateVisuals();
    };

    std::unique_ptr<DummyCharacter> testCharacter1;
    std::unique_ptr<DummyCharacter> testCharacter2;

    sf::Font font;  // State에서 한 번만 로드
    sf::Text instructionText;
    sf::Text resultText;

    std::string lastActionResult;

    // 캐릭터 생성 헬퍼 함수
    void CreateCharacters();

public:
    TestCharacterState();
    ~TestCharacterState() override = default;

    void Enter() override;
    void Exit() override;
    void Update(float deltaTime) override;
    void HandleInput(const sf::Event& event) override;
    void Render(sf::RenderWindow& window) override;
};