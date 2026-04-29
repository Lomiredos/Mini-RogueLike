#pragma once
#include "Condition.h"
#include "Player.h"

#include "GameManager.h"


class IsPlayerMoving : public Condition<Player> {
	bool OnTest(Player* owner) override {
		return abs(owner->getVelocityX()) > 0 || abs(owner->getVelocityY()) > 0;
	}
};