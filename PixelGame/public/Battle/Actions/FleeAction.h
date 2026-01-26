#pragma once

#include "../IBattleAction.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// µµ¸Á Çàµ¿
class FleeAction : public IBattleAction {

private:

	bool* fleeSuccessFlag; // µµ¸Á ¼º°ø ¿©ºÎ

public:

	FleeAction(bool* successFlag) : fleeSuccessFlag(successFlag) {}

	void Execute(Character* user, Character* target) override {

		if (!user || !user->IsAlive()) {

			return;

		}

		std::cout << "\n>>> " << user->GetName() << " tries to flee!" << std::endl;

		// 50% È®·ü·Î µµ¸Á
		int chance = rand() % 100;

		if (chance < 50) {

			std::cout << ">>> Fled successfully!" << std::endl;
			if (fleeSuccessFlag) {

				*fleeSuccessFlag = true;

			}

		}
		else {

			std::cout << ">>> Failed to flee!" << std::endl;
			if (fleeSuccessFlag) {

				*fleeSuccessFlag = false;

			}

		}
	
	}

	const char* GetName() const override {

		return "Flee";

	}

	const char* GetDescription() const override {

		return "Try to escape (50% chance)";

	}

};