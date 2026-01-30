#include "../public/Map/Maps/SnowdinMap.h"
#include <iostream>

SnowdinMap::SnowdinMap()
	: Map("Snowdin Forest", 25, 20, Constants::TILE_SIZE)
{

	// 설원 지역 몬스터
	possibleMonsterNames = { "Snowdrake", "Ice Cap", "Gyftrot" };

	// 보스 : Papyrus
	hasBoss = false;

	LoadMap();

}

void SnowdinMap::LoadMap()
{

	std::cout << "Loading Snowdin Map..." << std::endl;

    int layout[20][25] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,2,2,0,0,2,2,2,0,0,0,0,0,0,0,2,2,2,0,0,2,2,0,1},
    {1,0,2,2,0,0,2,2,2,0,0,0,0,0,0,0,2,2,2,0,0,2,2,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,0,1,1,1,0,0,1,0,1,0,0,1,1,1,0,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,0,1},
    {1,0,2,2,2,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,2,2,2,0,1},
    {1,0,2,2,2,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,2,2,2,0,1},
    {1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,1,1,1,0,1,1,1,0,0,0,0,0,0,0,0,1},
    {1,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,1},
    {1,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,1},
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

                if (y == 1) {

                    tiles[y][x].SetDestination("Ruins", sf::Vector2i(12, 17));

                }

                else if (y == 18) {

                    tiles[y][x].SetDestination("Snowdin Town", sf::Vector2i(14, 2));

                }
                
                break;

            default:

                type = TileType::Floor;
                tiles[y][x].SetType(type);
                break;

            }

        }

    }

    std::cout << "Snowdin loaded! Doors at top (Ruins) and bottom (Waterfall)." << std::endl;

}
