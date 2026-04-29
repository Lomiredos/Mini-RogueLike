#pragma once
#include "Condition.h"
#include "BaseEnemy.h"

// --- Conditions animation (utilisées par l'ancien système) ---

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

// --- Conditions state machine ---

class PlayerInRangeCondition : public Condition<BaseEnemy>
{
	bool OnTest(BaseEnemy* owner) override;
};

class PlayerOutOfRangeCondition : public Condition<BaseEnemy>
{
	bool OnTest(BaseEnemy* owner) override;
};

class IdleTimerExpiredCondition : public Condition<BaseEnemy>
{
	bool OnTest(BaseEnemy* owner) override;
};

class PatrolDoneCondition : public Condition<BaseEnemy>
{
	bool OnTest(BaseEnemy* owner) override;
};
