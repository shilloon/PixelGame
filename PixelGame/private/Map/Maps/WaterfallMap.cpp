#include "../public/Map/Maps/WaterfallMap.h"
#include <iostream>

WaterfallMap::WaterfallMap()
	: Map("Waterfall", 25, 20, Constants::TILE_SIZE)
{

	// 폭포 지역 몬스터
	possibleMonsterNames = { "Aaron", "Woshua", "Shyren" };

	// 보스 : Undyne
	hasBoss = false;

	LoadMap();

}

void WaterfallMap::LoadMap()
{

	std::cout << "Loading Waterfall Map..." << std::endl;

    int layout[20][25] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,1},  
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,2,0,0,1},
    {1,0,2,2,2,2,0,0,0,1,1,1,1,1,1,1,0,0,2,2,2,2,0,0,1},
    {1,0,2,2,2,2,0,0,0,1,0,0,0,0,0,1,0,0,2,2,2,2,0,0,1},
    {1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,0,1,1,1,1,1,0,0,0,0,0,1,1,1,1,0,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,1},
    {1,0,2,2,2,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,2,2,2,0,1},
    {1,0,2,2,2,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,2,2,2,0,1},
    {1,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,1},
    {1,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,1},
    {1,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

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
                tiles[y][x].SetDestination("Snowdin Town", sf::Vector2i(14, 17));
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

    chests.push_back(ChestData(sf::Vector2i(10, 10), "Tough Glove"));
    tiles[10][10].SetType(TileType::Chest);

    chests.push_back(ChestData(sf::Vector2i(15, 10), "Manly Bandanna"));
    tiles[10][15].SetType(TileType::Chest);

    std::cout << "Waterfall loaded! Door at top (Snowdin)." << std::endl;

}
