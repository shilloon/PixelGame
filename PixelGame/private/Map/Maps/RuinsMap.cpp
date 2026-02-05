#include "../public/Map/Maps/RuinsMap.h"
#include <iostream>

RuinsMap::RuinsMap()
	: Map("The Ruins", 25, 20, Constants::TILE_SIZE)
{

	// 폐허 지역 몬스터
	possibleMonsterNames = { "Froggit", "Whimsun", "Moldsmal" };

	// 보스 : Toriel
	hasBoss = true;
	bossName = "Toriel";

	LoadMap();

}

void RuinsMap::LoadMap()
{

	std::cout << "Loading Ruins Map..." << std::endl;

    int layout[20][25] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1},
        {1,0,2,2,2,2,2,0,1,0,0,0,0,0,0,0,1,0,2,2,2,2,2,0,1},
        {1,0,2,2,2,2,2,0,1,0,0,0,0,0,0,0,1,0,2,2,2,2,2,0,1},
        {1,0,2,2,2,2,2,0,1,0,0,0,0,0,0,0,1,0,2,2,2,2,2,0,1},
        {1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,1},
        {1,0,2,2,2,0,0,1,1,1,1,1,1,1,1,1,1,1,0,0,2,2,2,0,1},
        {1,0,2,2,2,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,2,2,2,0,1},
        {1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,1,1,1,1,0,1,1,0,0,0,0,0,0,0,0,0,1,1,0,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    // 레이아웃 적용
    for (int y = 0; y < height; ++y) {

        for (int x = 0; x < width; ++x) {

            TileType type;

            switch (layout[y][x]) {

            case 0:

                type = TileType::Floor;
                tiles[y][x].SetType(type);

                break;
                
            case 1:

                type = TileType::Wall;
                tiles[y][x].SetType(type);
                break;

            case 2:

                type = TileType::Grass;
                tiles[y][x].SetType(type);
                break;

            case 3:

                type = TileType::Door;
                tiles[y][x].SetType(type);

                tiles[y][x].SetDestination("Snowdin", sf::Vector2i(12, 2));
                break;

            default:

                type = TileType::Floor;
                tiles[y][x].SetType(type);
                break;

            }

        }

    }

    // 상자 아이템
    chests.clear();

    chests.push_back(ChestData(sf::Vector2i(3, 3), "Monster Candy"));
    tiles[3][3].SetType(TileType::Chest);

    chests.push_back(ChestData(sf::Vector2i(20, 3), "Stick"));
    tiles[3][20].SetType(TileType::Chest);

    chests.push_back(ChestData(sf::Vector2i(12, 10), "Bandage"));
    tiles[10][12].SetType(TileType::Chest);

    std::cout << "Ruins loaded! Exit to Snowdin at bottom center." << std::endl;

}
