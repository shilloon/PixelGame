#pragma once

#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

/*

	재사용 가능한 버튼 클래스

*/
class Button {

private:
	
	sf::RectangleShape shape;
	sf::Text text;
	sf::Font* font;

	sf::Color normalColor;
	sf::Color hoverColor;
	sf::Color pressedColor;
	sf::Color disabledColor;

	bool isHovered;
	bool isPressed;
	bool isEnabled;

	// 콜백 함수
	std::function<void()> onClick;

public:

	Button();
	Button(const sf::Vector2f& position, const sf::Vector2f& size, const std::string& label, sf::Font* font);

	// 마우스 위치 체크
	void Update(const sf::Vector2i& mousePos);

	// 클릭 처리
	bool HandleClick(const sf::Vector2i& mousePos);

	void HandleRelease();

	// 렌더링
	void Render(sf::RenderWindow& window);

	// Setters
	void SetPosition(const sf::Vector2f& pos);
	void SetSize(const sf::Vector2f& size);
	void SetText(const std::string& label);
	void SetTextColor(const sf::Color& color) { text.setFillColor(color); }
	void SetColors(const sf::Color& normal, const sf::Color& hover, const sf::Color& pressed, const sf::Color& disabled);
	void SetOnClick(std::function<void()> callback) { onClick = callback; }
	void SetEnabled(bool enabled)
	{

		isEnabled = enabled; 
	
		isPressed = false;

		if (!enabled) {

			isHovered = false;
			shape.setFillColor(sf::Color(80, 80, 80));

		}
		else {

			shape.setFillColor(normalColor);

		}
	}

	// Getters
	bool IsHovered() const { return isHovered; }
	bool IsEnabled() const { return isEnabled; }
	const std::string& GetText() const { return text.getString(); }
	const sf::Color& GetTextColor() const { return text.getFillColor(); }
	sf::FloatRect GetBounds() const { return shape.getGlobalBounds(); }

};