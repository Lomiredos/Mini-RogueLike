#include "PlayerAction.h"

void IdlePlayerAction::OnStart(Player* pOwner)
{
	if (idleAnimation == nullptr)
		idleAnimation = new Animation(128, 164, 16, 28, 3, 150.f);

}

void IdlePlayerAction::OnUpdate(Player* pOwner, float deltaTime)
{
	pOwner->textureRect = idleAnimation->update(deltaTime);
}

void IdlePlayerAction::OnEnd(Player* pOwner)
{
}

void MovePlayerAction::OnStart(Player* pOwner)
{
	if (moveAnimation == nullptr)
		moveAnimation = new Animation(192, 164, 16, 28, 3, 150.f);
}

void MovePlayerAction::OnUpdate(Player* pOwner, float deltaTime)
{
	pOwner->textureRect = moveAnimation->update(deltaTime);
}

void MovePlayerAction::OnEnd(Player* pOwner)
{
}
