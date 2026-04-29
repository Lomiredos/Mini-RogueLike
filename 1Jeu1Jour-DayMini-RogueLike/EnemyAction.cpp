#include "EnemyAction.h"
#include "GameManager.h"
#include "Player.h"


void IdleEnemyBaseAction::OnStart(BaseEnemy* pOwner)
{
	pOwner->setVelocity({ 0, 0 });
	pOwner->GetAnimator().play("Idle");
	pOwner->m_idleTimer    = 0.f;
	pOwner->m_idleDuration = GameManager::getInstance().getRandomNumber(2.f, 6.f);
}

void IdleEnemyBaseAction::OnUpdate(BaseEnemy* pOwner, float _dt)
{
	pOwner->m_idleTimer += _dt;
}


void PatrolEnemyBaseAction::OnStart(BaseEnemy* pOwner)
{
	pOwner->GetAnimator().play("Run");
	pOwner->m_patrolDone = false;

	const Grid* grid = GameManager::getInstance().getPathGrid();
	if (!grid) { pOwner->m_patrolDone = true; return; }

	MapCell pos = grid->WorldToCell(pOwner->getPosition());


	for (int attempt = 0; attempt < 30; attempt++)
	{
		int dx = GameManager::getInstance().getRandomNumber(-8, 8);
		int dy = GameManager::getInstance().getRandomNumber(-8, 8);
		int nx = pos.x + dx;
		int ny = pos.y + dy;
		if (grid->IsWalkable(nx, ny))
		{
			pOwner->calculatePath(grid->CellToWorld({ nx, ny }));
			return;
		}
	}
	
	pOwner->m_patrolDone = true;
}

void PatrolEnemyBaseAction::OnUpdate(BaseEnemy* pOwner, float _dt)
{
	if (pOwner->followPath())
		pOwner->m_patrolDone = true;
}


void RushEnemyBaseAction::OnStart(BaseEnemy* pOwner)
{
	pOwner->GetAnimator().play("Run");
	pOwner->m_pathTimer = 0.f;

	Player* player = GameManager::getInstance().getPlayer();
	if (player) pOwner->calculatePath(player->getPosition());
}

void RushEnemyBaseAction::OnUpdate(BaseEnemy* pOwner, float _dt)
{
	pOwner->m_pathTimer -= _dt;
	if (pOwner->m_pathTimer <= 0.f)
	{
		Player* player = GameManager::getInstance().getPlayer();
		if (player) pOwner->calculatePath(player->getPosition());
		pOwner->m_pathTimer = 0.5f;
	}
	pOwner->followPath();
}
