#pragma once
#include "Entity.h"
#include "Animation.h"
#include "StateMachine.h"
#include "SDL_image.h"

//#include <map>

class Player : public Entity
{
	bool m_isDead = false;
//	std::map<const char*, Animation*>;
	StateMachine<Player>* m_Animation;
	SDL_Rect textureRect = {0, 0, 0, 0};

public:
	Player(SDL_FRect _rect, float _speed);
	~Player();

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void reset(SDL_FRect _rect);

	void update(float _dt) override;

	void die();

	bool isDead() const { return m_isDead; }

	friend class IdlePlayerAction;
	friend class MovePlayerAction;
};
