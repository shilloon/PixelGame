#include "../public/Map/Maps/SnowdinTownMap.h"
#include <iostream>

SnowdinTownMap::SnowdinTownMap()
	: Map("Snowdin Town", 30, 20, Constants::TILE_SIZE)
{

	// 마을에는 몬스터가 없음
	possibleMonsterNames = {};

	hasBoss = false;

	LoadMap();

}

void SnowdinTownMap::LoadMap()
{

	std::cout << "Loading Snowdin Town..." << std::endl;

    int layout[20][30] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},  
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,1},
    {1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1},
    {1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1},  
    {1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,1,0,0,0,4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,1,1,1,1,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,1},
    {1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1}, 
    {1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1},
    {1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    for (int y = 0; y < height; ++y) {

        for (int x = 0; x < width; ++x) {

            TileType type;

            switch (layout[y][x]) {

            case 0:

                type = TileType::Floor;
                tiles[y][x].SetType(type);

                tiles[y][x].SetEncounterZone(false);
                break;

            case 1:

                type = TileType::Wall;
                tiles[y][x].SetType(type);
                break;

            case 3:

                type = TileType::Door;
                tiles[y][x].SetType(type);
                
                if (y == 1) {

                    tiles[y][x].SetDestination("Snowdin", sf::Vector2i(12, 17));

                }
                else if (y == 18) {

                    tiles[y][x].SetDestination("Waterfall", sf::Vector2i(12, 2));

                }

                break;

            case 4:

                type = TileType::Shop;
                tiles[y][x].SetType(type);

                {

                    ShopData shop(sf::Vector2i(x, y), "Snowdin Shop", "Snowdin ShopKeeper");

                    shop.itemForSale = {
                        "Monster Candy",
                        "Spider Donut",
                        "Cinnamon Bun",
                        "Butterscotch Pie",
                        "Toy Knife",
                        "Tough Glove",
                        "Faded Ribbon",
                        "Manly Bandanna"
                    };

                    shop.welcomeMessage = "Welcome to Snowdin Shop!\nWhat can i do for you?";
                    shop.buyMessage = "Thanks for your purchase!";
                    shop.sellMessage = "Thanks! i'll take good care of it.";
                    shop.exitMessage = "Come back soon!";
                    shops.push_back(shop);

                }

                break;

            }

        }

    }

    // 상자 아이템
    chests.clear();

    chests.push_back(ChestData(sf::Vector2i(8, 8), "Cinnamon Bun"));
    tiles[8][8].SetType(TileType::Chest);

    chests.push_back(ChestData(sf::Vector2i(20, 8), "Faded Ribbon"));
    tiles[8][20].SetType(TileType::Chest);

}
