#pragma once

#include "../IBattleAction.h"
#include <iostream>

// 기본 공격 행동
class AttackAction : public IBattleAction {

public:
	
	void Execute(Character* user, Character* target) override {

		if (!user || !target || !user->IsAlive() || !target->IsAlive()) {

			return;

		}

		std::cout << "\n>>> " << user->GetName() << " attacks " << target->GetName() << "!" << std::endl;

		int damage = user->CalculateDamage();
		target->TakeDamage(damage);

	}

	const char* GetName() const override {
		
		return "Attack";
	
	}

	const char* GetDescription() const override {

		return "Basic attack";

	}

};