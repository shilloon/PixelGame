#pragma once

#include <SFML/Graphics.hpp>
#include <string>

// 기본 Entity 정보만 관리 SRP
class Entity {

protected:

	std::string name;
	sf::Vector2f position;
	sf::Sprite sprite;
	sf::Texture texture;

	bool isActive; // 활성화 여부

public:

	Entity();
	Entity(const std::string& name, const sf::Vector2f& pos);
	virtual ~Entity() = default;

	// 순수 가상 함수
	virtual void Update(float deltaTime) = 0;
	virtual void Render(sf::RenderWindow& window) = 0;

	// Getter
	const std::string& GetName() const { return name; }
	const sf::Vector2f& GetPosition() const { return position; }
	bool IsActive() const { return isActive; }
	
	// setter
	void SetName(const std::string& newName) { name = newName; }
	void SetPosition(const sf::Vector2f& pos);
	void SetPosition(float x, float y);
	void SetActive(bool active) { isActive = active; }

	// Utility
	virtual sf::FloatRect GetBounds() const;

};