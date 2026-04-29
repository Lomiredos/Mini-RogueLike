#pragma once
#include "Action.h"
#include "BaseEnemy.h"

class IdleEnemyBaseAction : public Action<BaseEnemy>
{
	float m_timer = 0;
	float m_pauseTime;


	// Inherited via Action
	void OnStart(BaseEnemy* pOwner) override;
	void OnUpdate(BaseEnemy* pOwner, float _dt) override;
	void OnEnd(BaseEnemy* pOwner) override {};
};

class PatrolEnemyBaseAction : public Action<BaseEnemy>
{
	// Inherited via Action
	void OnStart(BaseEnemy* pOwner) override;
	void OnUpdate(BaseEnemy* pOwner, float _dt) override;
	void OnEnd(BaseEnemy* pOwner) override {};
};

class RushEnemyBaseAction : public Action<BaseEnemy>
{
	// Inherited via Action
	void OnStart(BaseEnemy* pOwner) override;
	void OnUpdate(BaseEnemy* pOwner, float _dt) override;
	void OnEnd(BaseEnemy* pOwner) override {};
};