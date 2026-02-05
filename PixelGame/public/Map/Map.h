#pragma once

#include "Tile.h"
#include "../Utils/Constants.h"
#include "../Entities/Monster.h"
#include "../Entities/Boss.h"
#include "../Items/IItem.h"
#include <vector>
#include <memory>
#include <string>

// 상자 정보
struct ChestData {

	sf::Vector2i position;
	std::string itemName;
	bool isOpened;

	ChestData(const sf::Vector2i& pos, const std::string& item)
		: position(pos), itemName(item), isOpened(false) {}

};

// 상점 정보
struct ShopData {

	sf::Vector2i position; // 상점 위치
	std::string shopName; // 상점 이름
	std::string shopKeeper; // 상점 주인 이름
	std::vector<std::string> itemForSale; // 판매 아이템 리스트
	std::string welcomeMessage; // 환영 메세지
	std::string buyMessage; // 구매 시 메세지
	std::string sellMessage; // 판매 시 메세지
	std::string exitMessage; // 나갈 때 메세지

	ShopData(const sf::Vector2i& pos, const std::string& name, const std::string& keeper)
		: position(pos), shopName(name), shopKeeper(keeper),
		welcomeMessage("Welcome!"),
		buyMessage("Thank you!"),
		sellMessage("Thanks for selling!"),
		exitMessage("Come again!") { }

};

// OCP - 맵 확장은 상속으로
class Map {

protected:

	std::string mapName;
	int width;
	int height;
	float tileSize;

	// 타일 그리드 [y][x]
	std::vector<std::vector<Tile>> tiles;

	// 맵 한정 몬스터들
	std::vector<std::string> possibleMonsterNames;

	std::vector<ChestData> chests;
	std::vector<ShopData> shops;

	// 보스
	bool hasBoss;
	std::string bossName;

public:

	Map(const std::string& name, int w, int h, float size = Constants::TILE_SIZE);
	virtual ~Map() = default;

	// 맵 로드
	virtual void LoadMap() = 0;

	// 충돌 체크
	bool IsWalkable(const sf::Vector2f& worldPos) const;
	bool IsWalkable(int gridX, int gridY) const;

	// 타일 가져오기
	Tile* GetTileAt(const sf::Vector2f& worldPos);
	Tile* GetTileAt(int gridX, int gridY);

	// 좌표 변환
	sf::Vector2i WorldToGrid(const sf::Vector2f& worldPos) const;
	sf::Vector2f GridToWorld(const sf::Vector2i& gridPos) const;

	// 랜덤 몬스터 생성
	std::unique_ptr<Monster> SpawnRandomMonster();

	// 보스 생성
	std::unique_ptr<Boss> SpawnBoss();

	// 상자 관련
	ChestData* GetChestAt(const sf::Vector2i& gridPos);
	bool OpenChest(const sf::Vector2i& gridPos);

	// 상점 관련
	ShopData* GetShopAt(const sf::Vector2i& gridPos);

	// 렌더링
	void Render(sf::RenderWindow& window);

	// Getters
	const std::string& GetName() const { return mapName; }
	int GetWidth() const { return width; }
	int GetHeight() const { return height; }
	float GetTileSize() const { return tileSize; }
	bool HasBoss() const { return hasBoss; }

};