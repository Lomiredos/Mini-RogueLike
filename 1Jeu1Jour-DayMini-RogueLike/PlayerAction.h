#pragma once
#include "Action.h"
#include "Player.h"

class IdlePlayerAction : public Action<Player>
{
	void OnStart(Player* pOwner) override;
	void OnUpdate(Player* pOwner, float deltaTime) override;
	void OnEnd(Player* pOwner) override;
};

