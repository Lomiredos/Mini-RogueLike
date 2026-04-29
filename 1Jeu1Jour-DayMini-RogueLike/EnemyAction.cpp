#include "EnemyAction.h"

void IdleEnemyAction::OnStart(Enemy* pOwner)
{
	if (m_Animation == nullptr)
		m_Animation = new Animation(0,0,0,0,0,0);
}

void IdleEnemyAction::OnUpdate(Enemy* pOwner, float deltaTime)
{
}

void IdleEnemyAction::OnEnd(Enemy* pOwner)
{
}

void RunEnemyAction::OnStart(Enemy* pOwner)
{
}

void RunEnemyAction::OnUpdate(Enemy* pOwner, float deltaTime)
{
}

void RunEnemyAction::OnEnd(Enemy* pOwner)
{
}
