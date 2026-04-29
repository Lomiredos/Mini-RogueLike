#pragma once
#include "Action.h"
#include "BaseEnemy.h"

class IdleEnemyBaseAction : public Action<BaseEnemy>
{
	void OnStart(BaseEnemy* pOwner) override;
	void OnUpdate(BaseEnemy* pOwner, float _dt) override;
	void OnEnd(BaseEnemy* pOwner) override {}
};

class PatrolEnemyBaseAction : public Action<BaseEnemy>
{
	void OnStart(BaseEnemy* pOwner) override;
	void OnUpdate(BaseEnemy* pOwner, float _dt) override;
	void OnEnd(BaseEnemy* pOwner) override {}
};

class RushEnemyBaseAction : public Action<BaseEnemy>
{
	void OnStart(BaseEnemy* pOwner) override;
	void OnUpdate(BaseEnemy* pOwner, float _dt) override;
	void OnEnd(BaseEnemy* pOwner) override {}
};
