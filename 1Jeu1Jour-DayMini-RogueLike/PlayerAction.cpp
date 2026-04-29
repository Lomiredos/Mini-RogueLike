#include "PlayerAction.h"

void IdlePlayerAction::OnStart(Player* pOwner)
{
	pOwner->GetAnimator().play("Idle");
}

void IdlePlayerAction::OnUpdate(Player* pOwner, float _dt)
{
}

void MovingPlayerAction::OnStart(Player* pOwner)
{
	pOwner->GetAnimator().play("Run");
}

void MovingPlayerAction::OnUpdate(Player* pOwner, float _dt)
{
}
