#pragma once
#include "Action.h"
#include "Player.h"

class IdlePlayerAction : public Action<Player>
{
	Animation* idleAnimation = nullptr;


	void OnStart(Player* pOwner) override;
	void OnUpdate(Player* pOwner, float deltaTime) override;
	void OnEnd(Player* pOwner) override;
};

class MovePlayerAction : public Action<Player>
{
	Animation* moveAnimation = nullptr;


	void OnStart(Player* pOwner) override;
	void OnUpdate(Player* pOwner, float deltaTime) override;
	void OnEnd(Player* pOwner) override;

};