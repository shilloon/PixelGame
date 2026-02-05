#pragma once

#include <SFML/Graphics.hpp>
#include <string>

// 타일 타입
enum class TileType {

	Floor, // 바닥
	Wall, // 벽 (충돌)
	Door, // 문 (맵 전환)
	Grass, // 풀 (랜덤 인카운터 발생)
	Shop, // 상점
	Chest // 상자
};

// SRP - 타일 하나의 정보만 관리

class Tile {

private:

	TileType type;
	sf::Vector2i gridPosition; // 그리드 상의 위치
	sf::RectangleShape visual;

	bool walkable;
	bool encounterZone; // 몬스터 조우 가능 지역

	std::string destinationMap;
	sf::Vector2i destinationPos;

public:

	Tile();
	Tile(TileType tileType, const sf::Vector2i& gridPos, float tileSize);

	// Getters
	TileType GetType() const { return type; }
	sf::Vector2i GetGridPosition() const { return gridPosition; }
	sf::Vector2f GetWorldPosition() const { return visual.getPosition(); }
	bool IsWalkable() const { return walkable; }
	bool IsEncounterZone() const { return encounterZone; }
	const std::string& GetDestinationMap() const { return destinationMap; }
	const sf::Vector2i& GetDestinationPos() const { return destinationPos;  }

	// Setters
	void SetType(TileType newType);
	void SetWalkable(bool canWalk) { walkable = canWalk; }
	void SetEncounterZone(bool isZone) { encounterZone = isZone; }
	void SetDestination(const std::string& mapName, const sf::Vector2i& pos);

	// 렌더링
	void Render(sf::RenderWindow& window);

	// 충돌 박스
	sf::FloatRect GetBounds() const { return visual.getGlobalBounds(); }

};