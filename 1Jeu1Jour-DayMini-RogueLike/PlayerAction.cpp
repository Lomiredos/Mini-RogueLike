#include "PlayerAction.h"

void IdlePlayerAction::OnStart(Player* pOwner)
{

}

void IdlePlayerAction::OnUpdate(Player* pOwner, float deltaTime)
{
	pOwner->getAnimation()->update(deltaTime);
}

void IdlePlayerAction::OnEnd(Player* pOwner)
{
}
