#pragma once
#include "Condition.h"
#include "Player.h"

#include "GameManager.h"

class PlayerStopMovingCondition : public Condition<Player>
{
	bool OnTest(Player* owner) override { 
		return owner->getVelocityX() == 0 && owner->getVelocityY() == 0; 
	}
};

class PlayerMovingCondition : public Condition<Player>
{
	bool OnTest(Player* owner) override {
		return	 owner->getVelocityX() != 0 || owner->getVelocityY() != 0;
	}
};

class PlayerGetHit : public Condition<Player>
{
	bool OnTest(Player* owner) override {}
};
