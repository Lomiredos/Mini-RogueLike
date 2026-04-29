#pragma once
#include "Action.h"
#include "Player.h"

class IdlePlayerAction : public Action<Player>
{
	// Inherited via Action
	void OnStart(Player* pOwner) override;
	void OnUpdate(Player* pOwner, float _dt) override;
	void OnEnd(Player* pOwner) override {};
};

class MovingPlayerAction : public Action<Player>
{
	// Inherited via Action
	void OnStart(Player* pOwner) override;
	void OnUpdate(Player* pOwner, float _dt) override;
	void OnEnd(Player* pOwner) override {};
};