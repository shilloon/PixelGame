#include "../public/Battle/UI/Button.h"
#include <iostream>

Button::Button()
	:font(nullptr),
	normalColor(sf::Color(70, 70, 70)),
	hoverColor(sf::Color(100, 100, 100)),
	pressedColor(sf::Color(50, 50, 50)),
	disabledColor(sf::Color(40, 40, 40)),
	isHovered(false),
	isPressed(false),
	isEnabled(true)
{

	shape.setSize(sf::Vector2f(150.0f, 50.0f));
	shape.setFillColor(normalColor);
	shape.setOutlineThickness(2.0f);
	shape.setOutlineColor(sf::Color::White);

}

Button::Button(const sf::Vector2f& position, const sf::Vector2f& size, const std::string& label, sf::Font* font)
	:font(nullptr),
	normalColor(sf::Color(70, 70, 70)),
	hoverColor(sf::Color(100, 100, 100)),
	pressedColor(sf::Color(50, 50, 50)),
	disabledColor(sf::Color(40, 40, 40)),
	isHovered(false),
	isPressed(false),
	isEnabled(true)
{

	shape.setSize(size);
	shape.setPosition(position);
	shape.setFillColor(normalColor);
	shape.setOutlineThickness(2.0f);
	shape.setOutlineColor(sf::Color::White);

	if (font) {

		text.setFont(*font);
		text.setString(label);
		text.setCharacterSize(20);
		text.setFillColor(sf::Color::White);

		// 텍스트를 버튼 중앙에 배치
		sf::FloatRect textBounds = text.getLocalBounds();
		text.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
		text.setPosition(position.x + size.x / 2.0f, position.y + size.y / 2.0f);

	}

}

void Button::Update(const sf::Vector2i& mousePos)
{

	if (!isEnabled) {

		isHovered = false;
		isPressed = false;
		shape.setFillColor(disabledColor);
		text.setFillColor(sf::Color(100, 100, 100));
		return;

	}

	// 마우스가 버튼 위에 있는지 체크
	sf::FloatRect bounds = shape.getGlobalBounds();
	bool mouseOver = bounds.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

	isHovered = mouseOver;

	// 상태에 따라 색상 변경
	if (isPressed) {

		shape.setFillColor(pressedColor);

	}
	else if (isHovered) {

		shape.setFillColor(hoverColor);

	}
	else {

		shape.setFillColor(normalColor);

	}

}

bool Button::HandleClick(const sf::Vector2i& mousePos)
{
	
	if (!isEnabled) {

		return false;

	}

	sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

	if (shape.getGlobalBounds().contains(mousePosF)) {

		isPressed = true;

		// 콜백 함수
		if (onClick) {

			onClick();

		}

		return true;

	}

	return false;

}

void Button::HandleRelease()
{

	isPressed = false;

	if (isHovered && isEnabled) {

		shape.setFillColor(hoverColor);

	}
	else {

		shape.setFillColor(normalColor);

	}
}

void Button::Render(sf::RenderWindow& window)
{

	sf::Vector2i mousePos = sf::Mouse::getPosition(window);

	if (shape.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {

		if (!isPressed && isEnabled) {

			shape.setFillColor(hoverColor);

		}

	}
	else {

		if (!isPressed && isEnabled) {

			shape.setFillColor(normalColor);

		}

	}

	if (!isEnabled) {

		shape.setFillColor(sf::Color(80, 80, 80));

	}

	window.draw(shape);

	window.draw(text);

}

void Button::SetPosition(const sf::Vector2f& pos)
{

	shape.setPosition(pos);

	if (font) {

		sf::Vector2f size = shape.getSize();
		sf::FloatRect textBounds = text.getLocalBounds();
		text.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
		text.setPosition(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f);

	}


}

void Button::SetSize(const sf::Vector2f& size)
{

	shape.setSize(size);

	if (font) {

		sf::Vector2f pos = shape.getPosition();
		sf::FloatRect textBounds = text.getLocalBounds();
		text.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
		text.setPosition(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f);

	}

}

void Button::SetText(const std::string& label)
{

	if (font) {

		text.setString(label);

		// 텍스트 재정렬
		sf::Vector2f pos = shape.getPosition();
		sf::Vector2f size = shape.getSize();
		sf::FloatRect textBounds = text.getLocalBounds();
		text.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
		text.setPosition(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f);

	}

}

void Button::SetColors(const sf::Color& normal, const sf::Color& hover, const sf::Color& pressed, const sf::Color& disabled)
{

	normalColor = normal;
	hoverColor = hover;
	pressedColor = pressed;
	disabledColor = disabled;

}
