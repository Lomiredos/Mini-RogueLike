#pragma once
#include "Condition.h"
#include "Enemy.h"

class EnemieStopMovingCondition : public Condition<Enemy>
{
	bool OnTest(Enemy* owner) override { return 1; }
};

class EnemieMovingCondition : public Condition<Enemy>
{
	bool OnTest(Enemy* owner) override { return 1; }
};

