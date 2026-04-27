#pragma once
#include "Entity.h"

class Player : public Entity
{
	bool m_isDead = false;

public:
	Player(SDL_FRect _rect, float _speed)
		: Entity(_rect, _speed) {}

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void reset(SDL_FRect _rect);

	void die();

	bool isDead() const { return m_isDead; }


};
