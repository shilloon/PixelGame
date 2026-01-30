#include "../public/Map/Maps/TestMap.h"
#include <iostream>

TestMap::TestMap()
	: Map("Test Dungeon", 20, 15, Constants::TILE_SIZE)
{

	// 맵에 나올 몬스터들
	possibleMonsterNames = { "Slime", "Goblin", "Bat" };

	// 보스 설정
	hasBoss = true;
	bossName = "Dragon";

	LoadMap();

}

void TestMap::LoadMap()
{

	std::cout << "Loading Test Map..." << std::endl;

	// 맵 레이아웃
	// 0 = Floor, 1 = Wall, 2 = Grass

    int layout[15][20] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,2,2,2,0,0,0,0,0,0,0,0,0,0,2,2,2,0,1},
        {1,0,2,2,2,0,0,1,1,1,1,1,0,0,0,2,2,2,0,1},
        {1,0,2,2,2,0,0,1,0,0,0,1,0,0,0,2,2,2,0,1},
        {1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,2,2,2,0,0,0,0,0,0,0,0,0,0,2,2,2,0,1},
        {1,0,2,2,2,0,0,0,0,0,0,0,0,0,0,2,2,2,0,1},
        {1,0,2,2,2,0,0,0,0,0,0,0,0,0,0,2,2,2,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    // 레이아웃에 따라 타일 설정
    for (int y = 0; y < height; ++y) {

        for (int x = 0; x < width; ++x) {

            TileType type;

            switch (layout[y][x]) {

            case 0:
                type = TileType::Floor;
                break;

            case 1:
                type = TileType::Wall;
                break;

            case 2:
                type = TileType::Grass;
                break;

            default:
                type = TileType::Floor;
                break;

            }

            tiles[y][x].SetType(type);

        }

    }

    std::cout << "Test Map loaded! Size: " << width << "x" << height << std::endl;

}
