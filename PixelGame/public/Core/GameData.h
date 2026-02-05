#pragma once

#include <set>
#include <string>
#include <SFML/System/Vector2.hpp>

// Singleton - 전역 게임 데이터 
class GameData {

private:

	static GameData* instance;

	// 열린 상자 ( 맵 + 좌표 )
	std::set<std::string> openedChests;

	GameData() = default;

public:

	static GameData* GetInstance() {

		if (!instance) {

			instance = new GameData();

		}

		return instance;

	}

	// 상자 열림 여부 확인
	bool IsChestOpened(const std::string& mapName, const sf::Vector2i& pos) {

		std::string key = mapName + "_" + std::to_string(pos.x) + "_" + std::to_string(pos.y);
		return openedChests.find(key) != openedChests.end();

	}

	// 상자 열림 상태 저장
	void MarkChestOpened(const std::string& mapName, const sf::Vector2i& pos) {

		std::string key = mapName + "_" + std::to_string(pos.x) + "_" + std::to_string(pos.y);
		openedChests.insert(key);

	}

	void Reset() {

		openedChests.clear();

	}

};