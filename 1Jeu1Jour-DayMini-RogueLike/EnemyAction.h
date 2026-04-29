#pragma once
#include "Action.h"
#include "Enemy.h"
#include "Animation.h"

class IdleEnemyAction : public Action<Enemy>
{
	Animation* m_Animation = nullptr;

	void OnStart(Enemy* pOwner) override;
	void OnUpdate(Enemy* pOwner, float deltaTime) override;
	void OnEnd(Enemy* pOwner) override;
};

class RunEnemyAction : public Action<Enemy>
{
	void OnStart(Enemy* pOwner) override;
	void OnUpdate(Enemy* pOwner, float deltaTime) override;
	void OnEnd(Enemy* pOwner) override;
};

