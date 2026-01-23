#include "../public/Entities/Entity.h"

Entity::Entity()
	: name("UnKnown"), position(0.0f, 0.0f), isActive(true)
	{ }

Entity::Entity(const std::string & name, const sf::Vector2f & pos)
	: name(name), position(pos), isActive(true)
	{ }

void Entity::SetPosition(const sf::Vector2f & pos)
{

	position = pos;
	sprite.setPosition(pos);

}

void Entity::SetPosition(float x, float y)
{

	SetPosition(sf::Vector2f(x, y));

}

sf::FloatRect Entity::GetBounds() const
{

	return sprite.getGlobalBounds();

}


