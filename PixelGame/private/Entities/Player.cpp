#include "../public/Entities/Player.h"
#include <iostream>
#include <cmath>

Player::Player()
	: Character("Frisk", sf::Vector2f(400.0f, 300.0f), 100, 15, 5, 1), moveSpeed(150.0f), velocity(0.0f, 0.0f), gold(0), facing(Direction::Down)
{

	// 비주얼 설정 ( 임시 )
	visualShape.setSize(sf::Vector2f(32.0f, 32.0f));
	visualShape.setFillColor(sf::Color::Cyan);
	visualShape.setOutlineColor(sf::Color::White);
	visualShape.setOutlineThickness(2.0f);
	visualShape.setOrigin(16.0f, 16.0f);
	visualShape.setPosition(position);

}

Player::Player(const std::string& name, const sf::Vector2f& startPos)
	: Character(name, startPos, 100, 15, 5, 1), moveSpeed(150.0f), velocity(0.0f, 0.0f), gold(0), facing(Direction::Down)
{

	visualShape.setSize(sf::Vector2f(32.0f, 32.0f));
	visualShape.setFillColor(sf::Color::Cyan);
	visualShape.setOutlineColor(sf::Color::White);
	visualShape.setOutlineThickness(2.0f);
	visualShape.setOrigin(16.0f, 16.0f);
	visualShape.setPosition(position);

}

void Player::Update(float deltaTime)
{

	if (!IsAlive()) {
		
		return;

	}

	// 입력 처리
	HandleMovementInput();

	// 위치 업데이트
	position += velocity * deltaTime;

	// 비주얼 업데이트
	UpdateVisual();

	// 속도 감쇠
	velocity *= 0.95f;
	if (std::abs(velocity.x) < 0.1f) velocity.x = 0.0f;
	if (std::abs(velocity.y) < 0.1f) velocity.y = 0.0f;

}

void Player::UpdateVisual()
{

	visualShape.setPosition(position);
	sprite.setPosition(position);

	// 방향에 따른 색상 미세 조정 ( 디버그용 )
	switch (facing) {

	case Direction::Up:
		visualShape.setFillColor(sf::Color(0, 255, 255));
		break;
	case Direction::Down:
		visualShape.setFillColor(sf::Color(0, 200, 255));
		break;
	case Direction::Left:
		visualShape.setFillColor(sf::Color(100, 255, 255));
		break;
	case Direction::Right:
		visualShape.setFillColor(sf::Color(0, 255, 200));
		break;

	}

}


void Player::Render(sf::RenderWindow& window)
{

	if (!IsAlive()) {

		// 죽었을 경우 회색으로
		visualShape.setFillColor(sf::Color(100, 100, 100));

	}

	window.draw(visualShape);

}

void Player::Move(const sf::Vector2f& direction, float deltaTime)
{

	position += direction * moveSpeed * deltaTime;
	UpdateVisual();

}

void Player::HandleMovementInput()
{

	sf::Vector2f inputDirection(0.0f, 0.0f);

	// WASD 또는 방향키
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {

		inputDirection.y -= 1.0f;
		facing = Direction::Up;

	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {

		inputDirection.y += 1.0f;
		facing = Direction::Down;

	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {

		inputDirection.x -= 1.0f;
		facing = Direction::Left;

	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {

		inputDirection.x += 1.0f;
		facing = Direction::Right;

	}

	// 대각선 이동 시 속도 정규화
	float length = std::sqrt(inputDirection.x * inputDirection.x + inputDirection.y * inputDirection.y);

	if (length != 0.0f) {
		inputDirection /= length;
	}

	// 속도 설정
	velocity = inputDirection * moveSpeed;

}

void Player::AddGold(int amount)
{

	gold += amount;
	std::cout << "Gained " << amount << " gold! Total: " << gold << std::endl;

}

bool Player::SpendGold(int amount)
{
	
	if (gold >= amount) {

		gold -= amount;
		std::cout << "Spent " << amount << " gold. Remaining: " << gold << std::endl;
		return true;

	}

	std::cout << "Not enough gold! Need: " << amount << ", Have: " << gold << std::endl;
	return false;

}

void Player::TakeDamage(int damage)
{

	Character::TakeDamage(damage);

	std::cout << ">>> Attacked By Enemy <<<" << std::endl;

}

void Player::Die()
{

	Character::Die();
	std::cout << "\n=======================" << std::endl;
	std::cout << "   GAME OVER" << std::endl;
	std::cout << "=======================" << std::endl;

	// TODO : 게임오버 화면 연출

}

sf::FloatRect Player::GetCollisionBounds() const
{
	
	// 실제 충돌 박스는 비주얼보다 약간 작게
	sf::Vector2f size(28.0f, 28.0f);
	sf::Vector2f offset(2.0f, 2.0f);
	return sf::FloatRect(position.x - 14.0f, position.y - 14.0f, size.x, size.y);

}

