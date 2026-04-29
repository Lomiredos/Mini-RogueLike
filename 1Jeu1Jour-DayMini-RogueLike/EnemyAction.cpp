#include "EnemyAction.h"
#include "GameManager.h"



void IdleEnemyBaseAction::OnStart(BaseEnemy* pOwner)
{
	pOwner->GetAnimator().play("Idle");
	m_pauseTime = GameManager::getInstance().getRandomNumber(3, 10);

}

void IdleEnemyBaseAction::OnUpdate(BaseEnemy* pOwner, float _dt)
{
	m_pauseTime += _dt;
}

void PatrolEnemyBaseAction::OnStart(BaseEnemy* pOwner)
{
	pOwner->GetAnimator().play("Run");
}

void PatrolEnemyBaseAction::OnUpdate(BaseEnemy* pOwner, float _dt)
{
}

void RushEnemyBaseAction::OnStart(BaseEnemy* pOwner)
{

	pOwner->GetAnimator().play("Run");
}

void RushEnemyBaseAction::OnUpdate(BaseEnemy* pOwner, float _dt)
{
}
