#include "../public/States/ExplorationState.h"
#include "../public/Utils/Constants.h"
#include "../public/Map/Maps/TestMap.h"
#include "../public/Items/ItemFactory.h"
#include "../public/states/InventoryState.h"
#include "../public/States/ShopState.h"
#include <iostream>
#include <sstream>
#include <cmath>

ExplorationState::ExplorationState(std::shared_ptr<Player> playerPtr, std::unique_ptr<Map> map)
	:player(playerPtr),
	currentMap(std::move(map)),
	encounterChance(0.05f),
	encounterCooldown(2.0f),
	encounterTimer(0.0f),
	lastEncounterTile(-999, -999),
	waitingForEnemyTurn(false),
	enemyTurnDelay(1.5f),
	enemyTurnTimer(0.0f),
	isTransitioning(false),
	transitionTimer(0.0f),
	transitionDuration(1.0f),
	nextMapName(""),
	nextMapSpawnPos(0, 0),
	showStats(false),
	showInteractionPrompt(false),
	nearbyChestPos(-1, -1),
	nearbyShopPos(-1, -1),
	shopEntryCooldown(1.0f),
	shopEntryTimer(0.0f),
	lastShopPosition(-999, -999)
{

	// 카메라 초기화
	camera.setSize(static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT));
	camera.setCenter(Constants::WINDOW_WIDTH / 2.0f, Constants::WINDOW_HEIGHT / 2.0f);

}

void ExplorationState::CheckRandomEncounter()
{

	if (!player || !currentMap) {

		return;

	}

	// 쿨다운 중일 시 조우 불가
	if (encounterTimer > 0.0f) {

		return;

	}

	// 현재 타일 가져오기
	Tile* currentTile = currentMap->GetTileAt(player->GetPosition());
	if (!currentTile) {

		return;

	}

	// 조우 가능 지역인지 확인
	if (!currentTile->IsEncounterZone()) {

		return;

	}

	// 현재 타일 위치
	sf::Vector2i currentGridPos = currentMap->WorldToGrid(player->GetPosition());

	// 같은 타일에서 연속 조우 방지
	if (currentGridPos == lastEncounterTile) {

		return;

	}

	// 랜덤 조우 판정
	float roll = (rand() % 100) / 100.0f;

	if (roll < encounterChance) {

		std::cout << "\n!!! Random Encounter !!!" << std::endl;

		// 몬스터 생성
		auto enemy = currentMap->SpawnRandomMonster();

		// 조우 정보 저장
		lastEncounterTile = currentGridPos;
		encounterTimer = encounterCooldown;

		// 전투 시작
		InitiateBattle(std::move(enemy));

	}

}

void ExplorationState::CheckDoorTransition()
{

	if (!player || !currentMap) {

		return;

	}

	// 현재 타일 불러오기
	Tile* currentTile = currentMap->GetTileAt(player->GetPosition());
	if (!currentTile) {

		return;

	}

	// 문인지 체크
	if (currentTile->GetType() != TileType::Door) {

		return;

	}

	// 목적지 정보 가져오기
	std::string destMap = currentTile->GetDestinationMap();
	sf::Vector2i destPos = currentTile->GetDestinationPos();

	if (destMap.empty()) {

		std::cout << "Warning: Door has no destination!" << std::endl;
		return;

	}

	std::cout << "\n[Door] Transitioning to: " << destMap << std::endl;

	// 맵 전환 시작
	TransitionToMap(destMap, destPos);

}

void ExplorationState::CheckNearbyChest()
{

	if (!player || !currentMap) {

		nearbyChestPos = sf::Vector2i(-1, -1);
		if (nearbyChestPos.x < 0) {

			showInteractionPrompt = false;

		}

		return;

	}

	// 플레이어 위치
	sf::Vector2i playerGrid = currentMap->WorldToGrid(player->GetPosition());

	// 플레이어 바라보는 방향 체크
	sf::Vector2i checkDir(0, 0);
	auto facing = player->GetFacingDirection();

	switch (facing) {

	case Player::Direction::Up:
		checkDir = sf::Vector2i(0, -1);
		break;

	case Player::Direction::Down:
		checkDir = sf::Vector2i(0, 1);
		break;

	case Player::Direction::Left:
		checkDir = sf::Vector2i(-1, 0);
		break;

	case Player::Direction::Right:
		checkDir = sf::Vector2i(1, 0);
		break;

	}

	sf::Vector2i checkPos = playerGrid + checkDir;

	// 맵 범위 체크
	if (checkPos.x < 0 || checkPos.x >= currentMap->GetWidth() || checkPos.y < 0 || checkPos.y >= currentMap->GetHeight()) {

		nearbyChestPos = sf::Vector2i(-1, -1);
		return;

	}

	// 상자 여부
	ChestData* chest = currentMap->GetChestAt(checkPos);
	if (chest && !chest->isOpened) {

		nearbyChestPos = checkPos;

		// 프롬프트 위치
		sf::Vector2f chestWorldPos = currentMap->GridToWorld(checkPos);
		interactionPrompt.setString("Press Z to open");
		interactionPrompt.setPosition(chestWorldPos.x - 30.0f, chestWorldPos.y - 40.0f);

		showInteractionPrompt = true;

	}
	else {

		nearbyChestPos = sf::Vector2i(-1, -1);

		if (nearbyShopPos.x < 0) {

			showInteractionPrompt = false;

		}

	}

}

void ExplorationState::CheckShopEntry()
{

	if (!player || !currentMap || !stateManager) {

		return;

	}

	if (shopEntryTimer > 0.0f) {

		return;

	}

	// 플레이어가 서 있는 타일
	sf::Vector2i playerGrid = currentMap->WorldToGrid(player->GetPosition());

	if (shopEntryTimer > 0.0f || playerGrid == lastShopPosition) {

		const Tile* currentTile = currentMap->GetTileAt(playerGrid.x, playerGrid.y);
		if (currentTile && currentTile->GetType() != TileType::Shop) {

			lastShopPosition = sf::Vector2i(-999, -999);

		}

		return;

	}

	const Tile* currentTile = currentMap->GetTileAt(playerGrid.x, playerGrid.y);
	if (currentTile && currentTile->GetType() == TileType::Shop) {

		ShopData* shop = currentMap->GetShopAt(playerGrid);
		if (shop) {

			std::cout << "\n[Entering Shop: " << shop->shopName << "]" << std::endl;

			lastShopPosition = playerGrid;
			shopEntryTimer = shopEntryCooldown;

			auto shopState = std::make_unique<ShopState>(player, shop);
			stateManager->PushState(std::move(shopState));

		}

	}
	else {

		if (lastShopPosition.x >= 0) {

			lastShopPosition = sf::Vector2i(-999, -999);

		}

	}

}

void ExplorationState::OpenChest()
{

	if (!player || !currentMap) {

		return;

	}

	ChestData* chest = currentMap->GetChestAt(nearbyChestPos);
	if (!chest || chest->isOpened) {

		return;

	}

	// 인벤토리 가득찬지 확인
	if (player->IsInventoryFull()) {

		std::cout << "\n=== INVENTORY FULL ===" << std::endl;
		std::cout << "Your inventory is full!" << std::endl;
		std::cout << "Make some space and try again." << std::endl;
		std::cout << "======================" << std::endl;

		// 상자 열지 않기
		return;
	}

	// 아이템 생성
	auto item = ItemFactory::CreateItem(chest->itemName);
	if (!item) {

		std::cout << "Error: Unknown item " << chest->itemName << std::endl;
		return;

	}

	// 인벤토리에 추가
	bool added = player->AddItem(item);
	if (added) {

		currentMap->OpenChest(nearbyChestPos);

		std::cout << "\n=== CHEST OPENED ===" << std::endl;
		std::cout << "Found: " << chest->itemName << "!" << std::endl;
		std::cout << "Added to inventory!" << std::endl;
		std::cout << "==================" << std::endl;

		showInteractionPrompt = false;

	}
	else {

		std::cout << "\n=== INVENTORY FULL ===" << std::endl;
		std::cout << "Could not add item." << std::endl;
		std::cout << "======================" << std::endl;

	}
}

void ExplorationState::TransitionToMap(const std::string& mapName, const sf::Vector2i& spawnPos)
{

	isTransitioning = true;
	transitionTimer = 0.0f;
	nextMapName = mapName;
	nextMapSpawnPos = spawnPos;

	std::cout << "\n=== MAP TRANSITION ===" << std::endl;
	std::cout << "Starting transition to: " << mapName << std::endl;
	std::cout << "Spawn position: (" << spawnPos.x << ", " << spawnPos.y << ")" << std::endl;

	// 전환 텍스트 설정
	if (font.getInfo().family != "") {

		std::string transitionMessage = "Entering " + mapName + "...";
		mapTransitionText.setString(transitionMessage);
		mapTransitionText.setFillColor(sf::Color::White);

		// 텍스트 화면 중앙 배치
		sf::FloatRect textBounds = mapTransitionText.getLocalBounds();
		mapTransitionText.setOrigin(textBounds.width / 2.0f, textBounds.height / 2.0f);
		mapTransitionText.setPosition(Constants::WINDOW_WIDTH / 2.0f, Constants::WINDOW_HEIGHT / 2.0f);

		std::cout << "Transition text set: \"" << transitionMessage << "\"" << std::endl;

	}
	else {

		std::cout << "Warning: Font not available for transition text!" << std::endl;

	}

}

void ExplorationState::InitiateBattle(std::unique_ptr<Monster> enemy)
{

	if (!enemy) {

		std::cout << "Error: No enemy to fight!" << std::endl;
		return;

	}

	std::cout << "Encountered: " << enemy->GetName() << "!" << std::endl;
	std::cout << "Starting battle..." << std::endl;

	// BattleState 생성 및 Push
	if (stateManager) {

		auto battleState = std::make_unique<BattleState>(player.get(), std::move(enemy));
		stateManager->PushState(std::move(battleState));

	}

	else {

		std::cout << "Error: StateManager not set!" << std::endl;

	}

}

void ExplorationState::UpdateCamera()
{

	if (!player) {

		return;

	}

	// 카메라가 플레이어를 따라감
	camera.setCenter(player->GetPosition());

	// 맵 경계 내로 카메라 제한
	float halfWidth = Constants::WINDOW_WIDTH / 2.0f;
	float halfHeight = Constants::WINDOW_HEIGHT / 2.0f;

	float mapWidth = currentMap->GetWidth() * currentMap->GetTileSize();
	float mapHeight = currentMap->GetHeight() * currentMap->GetTileSize();

	sf::Vector2f camCenter = camera.getCenter();

	// X축 제한
	if (camCenter.x - halfWidth < 0) {

		camCenter.x = halfWidth;

	}

	if (camCenter.x + halfWidth > mapWidth) {

		camCenter.x = mapWidth - halfWidth;

	}

	// Y축 제한
	if (camCenter.y - halfHeight < 0) {

		camCenter.y = halfHeight;

	}

	if (camCenter.y + halfHeight > mapHeight) {

		camCenter.y = mapHeight - halfHeight;

	}

	camera.setCenter(camCenter);

}

void ExplorationState::UpdateUI()
{

	if (font.getInfo().family == "") {

		return;

	}

	if (player) {

		std::stringstream ss;
		ss << player->GetName() << " Lv." << player->GetLevel() << "\n"
			<< "HP: " << player->GetHP() << "/" << player->GetMaxHP() << "\n"
			<< "Gold: " << player->GetGold() << "\n"
			<< "Map: " << currentMap->GetName();

		infoText.setString(ss.str());

	}

}

void ExplorationState::UpdateStatsDisplay()
{

	if (!player || font.getInfo().family == "") {

		return;

	}

	std::stringstream ss;

	// 이름
	ss << "Name:  " << player->GetName() << "\n\n";

	// 레벨
	ss << "LV  " << player->GetLevel() << "\n\n";

	// HP
	ss << "HP  " << player->GetHP() << " / " << player->GetMaxHP() << "\n\n";

	// 공격력/방어력
	ss << "AD  " << player->GetAttack() << "\n";
	ss << "DF  " << player->GetDefense() << "\n\n";

	// 골드
	ss << "GOLD  " << player->GetGold() << " G\n\n";

	// 경험치
	ss << "EXP:  " << player->GetExp() << "\n";
	ss << "NEXT:  " << player->GetExpForNextLevel() << "\n\n";

	// 위치
	ss << "Location:\n";
	ss << currentMap->GetName();

	statsContent.setString(ss.str());

	std::cout << "\n[UpdateStatsDisplay] Text set successfully" << std::endl;
	std::cout << "Text bounds: " << statsContent.getLocalBounds().width
		<< "x" << statsContent.getLocalBounds().height << std::endl;
	std::cout << "Text position: (" << statsContent.getPosition().x
		<< ", " << statsContent.getPosition().y << ")" << std::endl;

	std::cout << "\n" << ss.str() << std::endl;

}

void ExplorationState::Enter()
{

	std::cout << "\n=== Entering Exploration ===" << std::endl;
	std::cout << "Map: " << currentMap->GetName() << std::endl;

	// 플레이어 시작 위치 설정 (맵 중앙)
	if (player && !isTransitioning) {

		float startX = (currentMap->GetWidth() / 2.0f) * currentMap->GetTileSize();
		float startY = (currentMap->GetHeight() / 2.0f) * currentMap->GetTileSize();
		player->SetPosition(startX, startY);

	}

	// 폰트 로드
	bool fontLoaded = false;
	std::vector<std::string> fontPaths = {

		"C:/Windows/Fonts/arial.ttf",
		"C:/Windows/Fonts/malgun.ttf",
		"C:/Windows/Fonts/gulim.ttf",
		"arial.ttf"

	};

	for (const auto& path : fontPaths) {

		if (font.loadFromFile(path)) {

			std::cout << "Font loaded from: " << path << std::endl;
			fontLoaded = true;
			break;

		}

	}

	if (fontLoaded) {

		// 정보 텍스트
		infoText.setFont(font);
		infoText.setCharacterSize(16);
		infoText.setFillColor(sf::Color::White);

		// 안내 텍스트
		instructionText.setFont(font);
		instructionText.setString(
			"WASD: Move | C/I: Stats | X: Inventory\n"
			"Z: Interact (Chest)  | GREEN: Monsters | BROWN: Doors\n"
			"[DEBUG] L: +50 EXP | H: Heal | B: Battle\n"
			"[ITEM] 1:Candy 2:Knife 3:Ribbon 4:Use/Equip 5:List 0:Clear\n"
			"ESC: Exit"
		);
		instructionText.setCharacterSize(14);
		instructionText.setFillColor(sf::Color::Yellow);

		// 상호 작용 텍스트
		interactionPrompt.setFont(font);
		interactionPrompt.setString("Press Z to open");
		interactionPrompt.setCharacterSize(20);
		interactionPrompt.setFillColor(sf::Color::Yellow);
		interactionPrompt.setStyle(sf::Text::Bold);

		// 맵 전환 텍스트 초기화
		mapTransitionText.setFont(font);
		mapTransitionText.setCharacterSize(48);
		mapTransitionText.setFillColor(sf::Color::White);
		mapTransitionText.setStyle(sf::Text::Bold);
		mapTransitionText.setString("");

		// 스탯 화면 초기화
		statsBackground.setSize(sf::Vector2f(400.0f, 400.0f));
		statsBackground.setFillColor(sf::Color(20, 20, 40, 230));
		statsBackground.setOutlineThickness(3.0f);
		statsBackground.setFillColor(sf::Color::White);
		statsBackground.setPosition(
			(Constants::WINDOW_WIDTH - 400.0f) / 2.0f,
			(Constants::WINDOW_HEIGHT - 400.0f) / 2.0f
		);

		statsTitle.setFont(font);
		statsTitle.setString("=== STATS ===");
		statsTitle.setCharacterSize(32);
		statsTitle.setFillColor(sf::Color::Yellow);
		statsTitle.setStyle(sf::Text::Bold);

		sf::FloatRect titleBounds = statsTitle.getLocalBounds();
		statsTitle.setOrigin(titleBounds.width / 2.0f, 0);
		statsTitle.setPosition(
			Constants::WINDOW_WIDTH / 2.0f,
			(Constants::WINDOW_HEIGHT - 400.0f) / 2.0f + 20.0f
		);

		statsContent.setFont(font);
		statsContent.setCharacterSize(20);
		statsContent.setFillColor(sf::Color::White);
		statsContent.setPosition(
			(Constants::WINDOW_WIDTH - 400.0f) / 2.0f + 50.0f,
			(Constants::WINDOW_HEIGHT - 400.0f) / 2.0f + 80.0f
		);

		std::cout << "All UI text initialized successfully!" << std::endl;

	}

	std::cout << "Use WASD or Arrow Keys to move!" << std::endl;
	std::cout << "Press Z near a chest to open it!" << std::endl;
	std::cout << "Press C to view your stats!" << std::endl;
	std::cout << "Walk on green tiles (grass) to find monsters!" << std::endl;
	std::cout << "Walk on brown tiles (doors) to change maps!" << std::endl;

}

void ExplorationState::Exit()
{

	std::cout << "=== Exiting Exploration ===" << std::endl;

}

void ExplorationState::Update(float deltaTime)
{

	if (showStats) {

		UpdateStatsDisplay();
		return;

	}

	// 맵 전환
	if (isTransitioning) {

		transitionTimer += deltaTime;

		if (transitionTimer >= transitionDuration) {

			// 새 맵 로드
			std::cout << "\n[Transition Complete] Loading new map..." << std::endl;
			
			currentMap = MapFactory::CreateMap(nextMapName);

			// 플레이어 위치 설정
			if (player) {

				sf::Vector2f worldPos = currentMap->GridToWorld(nextMapSpawnPos);
				player->SetPosition(worldPos.x, worldPos.y);
				std::cout << "Player spawned at: (" << nextMapSpawnPos.x << ", " << nextMapSpawnPos.y << ")" << std::endl;
				std::cout << "Player world position: (" << worldPos.x << ", " << worldPos.y << ")" << std::endl;

			}

			// 전환 상태 리셋
			isTransitioning = false;
			transitionTimer = 0.0f;

			// 조우 쿨다운 리셋
			encounterTimer = encounterCooldown;

			// 상점 쿨다운 리셋
			shopEntryTimer = 0.0f;
			lastShopPosition = sf::Vector2i(-999, -999);

			std::cout << "=== Transition Complete ===" << std::endl;

		}

		return;

	}

	// 조우 쿨다운 감소
	if (encounterTimer > 0.0f) {

		encounterTimer -= deltaTime;

	}

	// 상점 쿨다운 감소
	if (shopEntryTimer > 0.0f) {

		shopEntryTimer -= deltaTime;

	}

	// 플레이어 업데이트
	if (player) {

		sf::Vector2f oldPos = player->GetPosition();
		player->Update(deltaTime);
		sf::Vector2f newPos = player->GetPosition();

		// 충돌 체크
		if (!currentMap->IsWalkable(newPos)) {

			// 이동 취소
			player->SetPosition(oldPos);
			player->SetVelocity(sf::Vector2f(0.0f, 0.0f));

		}
		else {

			// 문 체크
			CheckDoorTransition();

			// 랜덤 인카운터 체크
			CheckRandomEncounter();
			CheckShopEntry();

		}

		CheckNearbyChest();

	}

	// 카메라 업데이트
	UpdateCamera();

	// UI 업데이트
	UpdateUI();

}

void ExplorationState::HandleInput(const sf::Event& event)
{

	if (event.type == sf::Event::KeyPressed) {

		if (event.key.code == sf::Keyboard::Escape) {

			if (showStats) {

				showStats = false;
				std::cout << "Stats Closed." << std::endl;

			}
			else {

				std::cout << "Exiting exploration..." << std::endl;
				shouldExit = true;

			}

		}

		// 스탯 화면 토글
		if (event.key.code == sf::Keyboard::C) {

			showStats = !showStats;
			std::cout << (showStats ? "\n=== Opening Stats ===" : "=== Closing Stats ===") << std::endl;

		}

		// 인벤토리 열기
		if (event.key.code == sf::Keyboard::X) {

			if (!showStats && stateManager) {

				std::cout << "\n[Opening Inventory]" << std::endl;
				auto inventoryState = std::make_unique<InventoryState>(player);
				stateManager->PushState(std::move(inventoryState));

			}

		}

		// 상자 열기
		if (event.key.code == sf::Keyboard::Z) {

			if (showInteractionPrompt && !showStats) {

				if (nearbyChestPos.x >= 0) {

					OpenChest();

				}

			}

		}

		// 디버그 키
		if (!showStats) {

			if (event.key.code == sf::Keyboard::B) {

				std::cout << "\n[DEBUG] Forcing battle encounter!" << std::endl;
				auto enemy = currentMap->SpawnRandomMonster();
				InitiateBattle(std::move(enemy));

			}

			if (event.key.code == sf::Keyboard::L) {

				if (player) {

					std::cout << "\n[DEBUG] Gaining 50 EXP..." << std::endl;
					player->GainExp(50);

				}

			}

			if (event.key.code == sf::Keyboard::H) {

				if (player) {

					std::cout << "\n[DEBUG] Healing to full HP..." << std::endl;
					player->Heal(player->GetMaxHP());

				}

			}

			if (event.key.code == sf::Keyboard::Num1) {

				if (player) {

					std::cout << "\n[TEST] Adding Monster Candy..." << std::endl;
					auto item = ItemFactory::CreateItem("Monster Candy");
					if (item) {

						player->AddItem(item);

					}

				}

			}

			if (event.key.code == sf::Keyboard::Num2) {

				if (player) {

					std::cout << "\n[TEST] Adding Toy Knife..." << std::endl;
					auto item = ItemFactory::CreateItem("Toy Knife");
					if (item) {

						player->AddItem(item);

					}

				}

			}

			if (event.key.code == sf::Keyboard::Num3) {

				if (player) {

					std::cout << "\n[TEST] Adding Faded Ribbon..." << std::endl;
					auto item = ItemFactory::CreateItem("Faded Ribbon");
					if (item) {

						player->AddItem(item);

					}

				}

			}

			if (event.key.code == sf::Keyboard::Num4) {

				if (player) {

					static size_t itemIndex = 0;

					auto& inventory = player->GetInventory();
					if (inventory.empty()) {

						std::cout << "\n[TEST] Inventory is empty!" << std::endl;
						return;

					}

					// 인덱스 순환
					if (itemIndex >= inventory.size()) {

						itemIndex = 0;

					}

					auto item = inventory[itemIndex];
					std::cout << "\n[TEXT] Using Item " << (itemIndex + 1) << "/"
						<< inventory.size() << ": " << item->GetName() << std::endl;

					if (item->IsUsable()) {

						player->UseItem(item);

					}
					else if(item->IsEquipable()){
					
						auto equipment = std::dynamic_pointer_cast<IEquipable>(item);
						if (equipment) {

							player->EquipItem(equipment);

						}

						itemIndex++;

					}

				}

			}

			if (event.key.code == sf::Keyboard::Num5) {

				if (player) {

					std::cout << "\n=== INVENTORY ===" << std::endl;
					auto& inventory = player->GetInventory();
					if (inventory.empty()) {

						std::cout << " (empty)" << std::endl;

					}
					else {

						for (size_t i = 0; i < inventory.size(); ++i) {

							auto item = inventory[i];
							std::string marker = "";

							if (item->IsEquipable()) {

								auto equip = std::dynamic_pointer_cast<IEquipable>(item);
								if (equip == player->GetEquippedWeapon() || equip == player->GetEquippedArmor()) {

									marker = " [EQUIPPED]";

								}

							}

							std::cout << "  " << (i + 1) << ". " << item->GetName() << marker << std::endl;
							std::cout << "     " << item->GetDescription() << std::endl;

						}

					}

					std::cout << "\n=== EQUIPMENT ===" << std::endl;
					auto weapon = player->GetEquippedWeapon();
					auto armor = player->GetEquippedArmor();
					std::cout << "  Weapon: " << (weapon ? weapon->GetName() : "None") << std::endl;
					std::cout << "  Armor: " << (armor ? armor->GetName() : "None") << std::endl;
					std::cout << "==================" << std::endl;
				}

			}

			if (event.key.code == sf::Keyboard::Num0) {

				if (player) {

					std::cout << "\n[TEST] Clearing inventory and equipment..." << std::endl;
					player->UnequipWeapon();
					player->UnequipArmor();

					auto& inventory = player->GetInventory();
					while (!inventory.empty()) {

						player->RemoveItem(inventory[0]);

					}

					std::cout << "Inventory cleared!" << std::endl;

				}

			}

		}

	}

}

void ExplorationState::Render(sf::RenderWindow& window)
{

	// 월드 뷰 적용
	window.setView(camera);

	// 맵 렌더링
	if (currentMap) {

		currentMap->Render(window);

	}

	// 플레이어 렌더링
	if (player && !isTransitioning) {

		player->Render(window);

	}

	// 상호작용 프롬프트 
	if (showInteractionPrompt && !showStats && !isTransitioning && font.getInfo().family != "") {

		window.draw(interactionPrompt);

	}

	// UI는 기본 뷰로 렌더링 (화면 고정)
	window.setView(window.getDefaultView());

	// 일반 UI
	if (!isTransitioning && font.getInfo().family != "") {

		// 정보 텍스트
		infoText.setPosition(10.0f, 10.0f);
		window.draw(infoText);

		// 안내 텍스트
		instructionText.setPosition(10.0f, Constants::WINDOW_HEIGHT - 100.0f);
		window.draw(instructionText);

	}

	// 맵 전환 효과
	if (isTransitioning && font.getInfo().family != "") {

		sf::RectangleShape overlay;
		overlay.setSize(sf::Vector2f(
			static_cast<float>(Constants::WINDOW_WIDTH),
			static_cast<float>(Constants::WINDOW_HEIGHT)
		));
		overlay.setFillColor(sf::Color(0, 0, 0, 200));
		window.draw(overlay);

		// 페이드 효과 계산
		float alpha = 255.0f;
		if (transitionTimer < 0.3f) {

			alpha = (transitionTimer / 0.3f) * 255.0f;

		}
		else if (transitionTimer > transitionDuration - 0.3f) {

			alpha = ((transitionDuration - transitionTimer) / 0.3f) * 255.0f;

		}

		// 텍스트 색상 설정
		sf::Color textColor = sf::Color::White;
		textColor.a = static_cast<sf::Uint8>(std::max(0.0f, std::min(255.0f, alpha)));
		mapTransitionText.setFillColor(textColor);

		// 텍스트 그리기
		window.draw(mapTransitionText);

	}

	// 스탯 화면
	if (showStats && font.getInfo().family != "" && player) {
		// 전체 화면 
		sf::RectangleShape fullOverlay;
		fullOverlay.setSize(sf::Vector2f(
			static_cast<float>(Constants::WINDOW_WIDTH),
			static_cast<float>(Constants::WINDOW_HEIGHT)
		));
		fullOverlay.setFillColor(sf::Color(0, 0, 0, 200));
		window.draw(fullOverlay);

		// 스탯 박스
		sf::RectangleShape box;
		box.setSize(sf::Vector2f(450.0f, 480.0f)); 
		box.setFillColor(sf::Color(0, 0, 0, 255));
		box.setOutlineThickness(5.0f);
		box.setOutlineColor(sf::Color::Yellow);
		box.setPosition(175.0f, 60.0f); 
		window.draw(box);

		// 타이틀
		sf::Text title;
		title.setFont(font);
		title.setString("=== STATS ===");
		title.setCharacterSize(36);
		title.setFillColor(sf::Color::Yellow);
		title.setStyle(sf::Text::Bold);

		// 타이틀 중앙 정렬
		sf::FloatRect titleBounds = title.getLocalBounds();
		title.setOrigin(titleBounds.width / 2.0f, 0);
		title.setPosition(400.0f, 70.0f); 
		window.draw(title);

		// 스탯 내용
		float startX = 210.0f;
		float startY = 140.0f;
		float lineHeight = 32.0f;

		// Name
		sf::Text nameLabel;
		nameLabel.setFont(font);
		std::string playerName = player->GetName();
		if (playerName.empty()) {

			playerName = "UNKNOWN";
			std::cout << "[WARNING] Player name is empty!" << std::endl;

		}
		nameLabel.setString(playerName);
		nameLabel.setCharacterSize(24);
		nameLabel.setFillColor(sf::Color::White);
		nameLabel.setPosition(startX, startY);
		window.draw(nameLabel);

		startY += lineHeight * 1.3f;

		// Level
		sf::Text levelText;
		levelText.setFont(font);
		std::stringstream lvSS;
		lvSS << "LV  " << player->GetLevel();
		levelText.setString(lvSS.str());
		levelText.setCharacterSize(22);
		levelText.setFillColor(sf::Color::White);
		levelText.setPosition(startX, startY);
		window.draw(levelText);

		startY += lineHeight;

		// HP
		sf::Text hpText;
		hpText.setFont(font);
		std::stringstream hpSS;
		hpSS << "HP  " << player->GetHP() << " / " << player->GetMaxHP();
		hpText.setString(hpSS.str());
		hpText.setCharacterSize(22);
		hpText.setFillColor(sf::Color::White);
		hpText.setPosition(startX, startY);
		window.draw(hpText);

		startY += lineHeight * 1.3f;

		// Attack
		sf::Text atText;
		atText.setFont(font);
		std::stringstream atSS;
		atSS << "AT  " << player->GetAttack();
		atText.setString(atSS.str());
		atText.setCharacterSize(22);
		atText.setFillColor(sf::Color::White);
		atText.setPosition(startX, startY);
		window.draw(atText);

		startY += lineHeight;

		// Defense
		sf::Text dfText;
		dfText.setFont(font);
		std::stringstream dfSS;
		dfSS << "DF  " << player->GetDefense();
		dfText.setString(dfSS.str());
		dfText.setCharacterSize(22);
		dfText.setFillColor(sf::Color::White);
		dfText.setPosition(startX, startY);
		window.draw(dfText);

		startY += lineHeight * 1.3f;

		// Gold
		sf::Text goldText;
		goldText.setFont(font);
		std::stringstream goldSS;
		goldSS << "GOLD  " << player->GetGold() << " G";
		goldText.setString(goldSS.str());
		goldText.setCharacterSize(22);
		goldText.setFillColor(sf::Color(255, 215, 0)); 
		goldText.setPosition(startX, startY);
		window.draw(goldText);

		startY += lineHeight * 1.3f;

		// EXP
		sf::Text expText;
		expText.setFont(font);
		std::stringstream expSS;
		expSS << "EXP:  " << player->GetExp();
		expText.setString(expSS.str());
		expText.setCharacterSize(20);
		expText.setFillColor(sf::Color(150, 255, 150));
		expText.setPosition(startX, startY);
		window.draw(expText);

		startY += lineHeight * 0.9f;

		// Next Level
		sf::Text nextText;
		nextText.setFont(font);
		std::stringstream nextSS;
		nextSS << "NEXT: " << player->GetExpForNextLevel();
		nextText.setString(nextSS.str());
		nextText.setCharacterSize(20);
		nextText.setFillColor(sf::Color(150, 255, 150));
		nextText.setPosition(startX, startY);
		window.draw(nextText);

		startY += lineHeight * 1.2f;

		// Location
		sf::Text locationText;
		locationText.setFont(font);
		std::stringstream locSS;
		locSS << "Location: " << currentMap->GetName();
		locationText.setString(locSS.str());
		locationText.setCharacterSize(18);
		locationText.setFillColor(sf::Color(200, 200, 255));
		locationText.setPosition(startX, startY);
		window.draw(locationText);

		// 닫기 안내
		sf::Text closeText;
		closeText.setFont(font);
		closeText.setString("Press C, I or ESC to close");
		closeText.setCharacterSize(16);
		closeText.setFillColor(sf::Color::Yellow);

		// 중앙 정렬
		sf::FloatRect closeBounds = closeText.getLocalBounds();
		closeText.setOrigin(closeBounds.width / 2.0f, 0);
		closeText.setPosition(400.0f, 510.0f);
		window.draw(closeText);
	}

}

