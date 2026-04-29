#pragma once
#include "Entity.h"
#include "StateMachine.h"
#include "PathFinder.h"

class Enemy : public Entity
{
	bool m_isDead = false;
	StateMachine<Enemy>* m_Animation;
	SDL_Rect textureRect = { 0, 0, 0, 0 };

	Vector2D spawnPos;

	std::vector<MapCell> path;
	int   pathIndex    = 0;
	float m_pathTimer  = 0.f;

public:
	Enemy(SDL_FRect _rect, float _speed);
	~Enemy();

	void calculatePath();
	//void followPlayer(Vector2D position);
	//void goTobase(Vector2D position);

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void reset(SDL_FRect _rect);

	void update(float _dt) override;

	void die();

	bool isDead() const { return m_isDead; }

	friend class IdleEnemyAction;
	friend class MoveEnemyAction;
};

