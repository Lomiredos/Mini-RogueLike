#pragma once
#include "AliveEntity.h"
#include "StateMachine.h"

class BaseEnemy : public AliveEntity
{
	bool m_isDead = false;
	StateMachine<BaseEnemy> m_stateMachine;

public:
	BaseEnemy(SDL_FRect _rect, float _speed, int _hp) : AliveEntity(_rect, _speed, _hp), m_stateMachine(this, 3) 
	{
		//##TODO remplir la stateMachine -> check player
	}


	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void update(float _dt) override;

	void die();
	bool isDead() const { return m_isDead; }

};

