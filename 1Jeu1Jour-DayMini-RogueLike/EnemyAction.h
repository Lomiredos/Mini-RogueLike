#pragma once
#include "Action.h"
#include "Enemy.h"
#include "Animation.h"

class IdleEnemyAction : public Action<Enemy>
{
	Animation* idleAnimation = nullptr;

	void OnStart(Enemy* pOwner) override;
	void OnUpdate(Enemy* pOwner, float deltaTime) override;
	void OnEnd(Enemy* pOwner) override;
};

class MoveEnemyAction : public Action<Enemy>
{
	Animation* moveAnimation = nullptr;


	void OnStart(Enemy* pOwner) override;
	void OnUpdate(Enemy* pOwner, float deltaTime) override;
	void OnEnd(Enemy* pOwner) override;
};

