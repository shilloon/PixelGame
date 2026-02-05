#include "../public/Map/Tile.h"
#include "../public/Utils/Constants.h"

Tile::Tile()
	:type(TileType::Floor),
	gridPosition(0, 0),
	walkable(true),
	encounterZone(false),
	destinationMap(""),
	destinationPos(0, 0)
{

	visual.setSize(sf::Vector2f(Constants::TILE_SIZE, Constants::TILE_SIZE));	
	visual.setFillColor(sf::Color::White);

}

Tile::Tile(TileType tileType, const sf::Vector2i& gridPos, float tileSize)
	:type(tileType),
	gridPosition(gridPos),
	walkable(true),
	encounterZone(false),
	destinationMap(""),
	destinationPos(0, 0)
{

	visual.setSize(sf::Vector2f(tileSize, tileSize));
	visual.setPosition(static_cast<float>(gridPos.x) * tileSize, static_cast<float>(gridPos.y) * tileSize);

	SetType(tileType);

}

void Tile::SetType(TileType newType)
{

	type = newType;

	// 타입에 따라 색상과 속성 설정
	switch (type) {

	case TileType::Floor:
		visual.setFillColor(sf::Color(200, 200, 200)); 
		walkable = true;
		encounterZone = false;
		break;

	case TileType::Wall:
		visual.setFillColor(sf::Color(50, 50, 50));
		walkable = false;
		encounterZone = false;
		break;

	case TileType::Door:
		visual.setFillColor(sf::Color(139, 69, 19));
		walkable = true;
		encounterZone = false;
		break;

	case TileType::Grass:
		visual.setFillColor(sf::Color(34, 139, 34));
		walkable = true;
		encounterZone = true;
		break;

	case TileType::Shop:
		visual.setFillColor(sf::Color(255, 215, 0));
		walkable = true;
		encounterZone = false;
		break;
		
	case TileType::Chest:
		visual.setFillColor(sf::Color(160, 82, 45));
		walkable = false;
		encounterZone = false;

	}

	// 테두리 추가
	visual.setOutlineThickness(1.0f);
	visual.setOutlineColor(sf::Color(30, 30, 30));

}

void Tile::SetDestination(const std::string& mapName, const sf::Vector2i& pos)
{

	destinationMap = mapName;
	destinationPos = pos;

}

void Tile::Render(sf::RenderWindow& window)
{

	window.draw(visual);

}
