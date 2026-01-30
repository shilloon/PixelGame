#include "../public/Map/Map.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

Map::Map(const std::string& name, int w, int h, float size)
	: mapName(name),
	width(w),
	height(h),
	tileSize(size),
	hasBoss(false)
{
	
	// 타일 그리드 초기화
	tiles.resize(height);
	for (int y = 0; y < height; y++) {

		tiles[y].resize(width);
		for (int x = 0; x < width; x++) {

			tiles[y][x] = Tile(TileType::Floor, sf::Vector2i(x, y), tileSize);

		}

	}

}

bool Map::IsWalkable(const sf::Vector2f& worldPos) const
{
	
	sf::Vector2i gridPos = WorldToGrid(worldPos);
	return IsWalkable(gridPos.x, gridPos.y);

}

bool Map::IsWalkable(int gridX, int gridY) const
{
	
	// 범위 체크
	if (gridX < 0 || gridX >= width || gridY < 0 || gridY >= height) {

		return false;

	}

	return tiles[gridY][gridX].IsWalkable();

}

Tile* Map::GetTileAt(const sf::Vector2f& worldPos)
{
	
	sf::Vector2i gridPos = WorldToGrid(worldPos);
	return GetTileAt(gridPos.x, gridPos.y);

}

Tile* Map::GetTileAt(int gridX, int gridY)
{
	
	if (gridX < 0 || gridX >= width || gridY < 0 || gridY >= height) {

		return nullptr;

	}

	return &tiles[gridY][gridX];

}

sf::Vector2i Map::WorldToGrid(const sf::Vector2f& worldPos) const
{
	
	int gridX = static_cast<int>(std::floor(worldPos.x / tileSize));
	int gridY = static_cast<int>(std::floor(worldPos.y / tileSize));
	
	return sf::Vector2i(gridX, gridY);

}

sf::Vector2f Map::GridToWorld(const sf::Vector2i& gridPos) const
{
	
	return sf::Vector2f(gridPos.x * tileSize, gridPos.y * tileSize);

}

std::unique_ptr<Monster> Map::SpawnRandomMonster()
{
	
	if (possibleMonsterNames.empty()) {

		// 기본 몬스터
		return std::make_unique<Monster>(
			"Slime", sf::Vector2f(0, 0),
			50, 10, 3, 1, 15, 10,
			Monster::BehaviorType::Aggressive
		);

	}

	// 랜덤으로 몬스터 선택
	int index = rand() % possibleMonsterNames.size();
	std::string monsterName = possibleMonsterNames[index];

	// 이름에 따라 몬스터 생성 ( TODO: 팩토리 패턴으로 개선)
	if (monsterName == "Slime") {

		auto monster = std::make_unique<Monster>(
			"Slime", sf::Vector2f(0, 0),
			50, 10, 3, 1, 15, 10,
			Monster::BehaviorType::Aggressive
		);
		monster->SetColor(sf::Color::Green);
		
		return monster;

	}

	else if (monsterName == "Goblin") {

		auto monster = std::make_unique<Monster>(
			"Goblin", sf::Vector2f(0, 0),
			70, 15, 5, 2, 25, 15,
			Monster::BehaviorType::Aggressive
		);
		monster->SetColor(sf::Color(139, 69, 19));

		return monster;

	}

	else if (monsterName == "Bat") {

		auto monster = std::make_unique<Monster>(
			"Bat", sf::Vector2f(0, 0),
			40, 18, 2, 2, 20, 12,
			Monster::BehaviorType::Aggressive
		);
		monster->SetColor(sf::Color(64, 64, 64));

		return monster;

	}

	return std::make_unique<Monster>(
		monsterName, sf::Vector2f(0, 0),
		50, 10, 3, 1, 15, 10,
		Monster::BehaviorType::Aggressive
	);

}

std::unique_ptr<Boss> Map::SpawnBoss()
{
	
	if (!hasBoss) {

		return nullptr;

	}

	// 보스 생성
	auto boss = std::make_unique<Boss>(
		bossName, "The Destroyer", sf::Vector2f(0, 0),
		300, 25, 15, 10, 500, 200
	);

	return boss;

}

void Map::Render(sf::RenderWindow& window)
{

	// 모든 파일 랜더링
	for (int y = 0; y < height; ++y) {

		for (int x = 0; x < width; ++x) {

			tiles[y][x].Render(window);

		}

	}

}

