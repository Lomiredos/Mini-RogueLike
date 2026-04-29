#pragma once
#include "Condition.h"
#include "Enemy.h"

class EnemieStopMovingCondition : public Condition<Enemy>
{
	bool OnTest(Enemy* owner) override {
		return owner->getVelocityX() == 0 && owner->getVelocityY() == 0;
	}
};

class EnemieMovingCondition : public Condition<Enemy>
{
	bool OnTest(Enemy* owner) override {
		return owner->getVelocityX() != 0 || owner->getVelocityY() != 0;
	}
};

