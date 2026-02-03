#pragma once

#include <string>

// ISP - 아이템 기본 인터페이스
class IItem {

protected:

	std::string name;
	std::string description;
	int price;
	int sellPrice;
	bool important; // 버리기 불가 아이템

public:

	virtual ~IItem() = default;

	// 순수 가상 함수
	virtual const char* GetName() const = 0;
	virtual const char* GetDescription() const = 0;
	virtual int GetPrice() const = 0;
	virtual int GetSellPrice() const = 0;
	virtual bool IsImportant() const = 0;

	// 아이템 타입 확인용
	virtual bool IsUsable() const { return false; }
	virtual bool IsEquipable() const { return false; }

};