#pragma once
#include "Condition.h"

#include "BaseEnemy.h"

class EnemieStopMovingCondition : public Condition<BaseEnemy>
{
	bool OnTest(BaseEnemy* owner) override {
		return owner->getVelocityX() == 0 && owner->getVelocityY() == 0;
	}
};

class EnemieMovingCondition : public Condition<BaseEnemy>
{
	bool OnTest(BaseEnemy* owner) override {
		return owner->getVelocityX() != 0 || owner->getVelocityY() != 0;
	}
};

