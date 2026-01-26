#pragma once

#include "../Entities/Character.h"

// ISP - 전투 행동 인터페이스
class IBattleAction {

public:
	
	virtual ~IBattleAction() = default;

	// 행동 실행
	virtual void Execute(Character* user, Character* target) = 0;

	// 행동 이름
	virtual const char* GetName() const = 0;

	// 행동 설명
	virtual const char* GetDescription() const = 0;

};