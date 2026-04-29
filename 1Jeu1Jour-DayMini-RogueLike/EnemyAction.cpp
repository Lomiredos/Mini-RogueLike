#include "EnemyAction.h"

void IdleEnemyAction::OnStart(Enemy* pOwner)
{
	if (idleAnimation == nullptr)
		idleAnimation = new Animation(16, 428, 32, 36, 4, 150.f);
}

void IdleEnemyAction::OnUpdate(Enemy* pOwner, float deltaTime)
{
	pOwner->textureRect = idleAnimation->update(deltaTime);
}

void IdleEnemyAction::OnEnd(Enemy* pOwner)
{
}

void MoveEnemyAction::OnStart(Enemy* pOwner)
{
	if (moveAnimation == nullptr)
		moveAnimation = new Animation(144, 428, 32, 36, 4, 150.f);

}

void MoveEnemyAction::OnUpdate(Enemy* pOwner, float deltaTime)
{
}

void MoveEnemyAction::OnEnd(Enemy* pOwner)
{
}
