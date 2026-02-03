#pragma once

#include "IItem.h"
#include <memory>
#include <string>

// Factory Pattern - 아이템 생성 기능
class ItemFactory {

public:

	static std::shared_ptr<IItem> CreateItem(const std::string& itemName);

};