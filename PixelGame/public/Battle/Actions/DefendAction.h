#pragma once

#include "../IBattleAction.h"
#include <iostream>

// 방어 행동( 받는 데미지 감소 )
class DefendAction : public IBattleAction {

private:

	int defenseBoost;

public:

	DefendAction(int boost = 5) : defenseBoost(boost) {}

	void Execute(Character* user, Character* target) override {

		if (!user || !user->IsAlive()) {

			return;

		}

		std::cout << "\n>>> " << user->GetName() << " takes a defensive stance!" << std::endl;

		// 일시적으로 방어력 증가
		int currentDefense = user->GetDefense();
		user->SetDefense(currentDefense + defenseBoost);

		std::cout << "Defense +" << defenseBoost << "!" << std::endl;

	}

	const char* GetName() const override {

		return "Defend";

	}

	const char* GetDescription() const override {

		return "Increase defense temporarily";

	}

};