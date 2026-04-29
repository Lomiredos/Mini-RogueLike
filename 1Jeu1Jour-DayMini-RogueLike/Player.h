#pragma once
#include "Entity.h"
#include "Animation.h"
#include "StateMachine.h"
#include "SDL_image.h"

class Player : public Entity
{
	bool m_isDead = false;
	StateMachine<Player>* m_Animation;
	SDL_Rect textureRect = {0, 0, 0, 0};
	int animationPosX;
	int animationPosY;
	int animationWidth;
	int animationHeigth; 

public:
	Player(SDL_FRect _rect, float _speed);
	~Player();

	void InitAnimation(int posX, int posY, int width, int height);

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void reset(SDL_FRect _rect);

	void update(float _dt) override;

	void die();

	bool isDead() const { return m_isDead; }



	friend class IdlePlayerAction;
	friend class MovePlayerAction;
};
