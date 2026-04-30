#pragma once
#include "AliveEntity.h"
#include "StateMachine.h"
#include "SDL_image.h"
#include "AssetsManager.h"

class Player : public AliveEntity
{
	bool m_isDead = false;
	StateMachine<Player> m_stateMachine = StateMachine<Player>(this, 2);

public:
	Player(SDL_FRect _rect, float _speed, int _hp);

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void reset(SDL_FRect _rect);

	void update(float _dt) override;
	void die();
	bool isDead() const { return m_isDead; }
	bool isPlayer() const override{ return true; }


	friend class IdlePlayerAction;
	friend class MovePlayerAction;
};
