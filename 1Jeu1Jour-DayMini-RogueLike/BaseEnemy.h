#pragma once
#include "AliveEntity.h"
#include "AssetsManager.h"
#include "StateMachine.h"
#include "PathFinder.h"
#include "Coin.h"

class BaseEnemy : public AliveEntity
{

	std::vector<MapCell> m_path;
	int   m_pathIndex = 0;
	float m_pathTimer = 0.f;


	float m_idleTimer    = 0.f;
	float m_idleDuration = 3.f;
	bool  m_patrolDone   = false;


	StateMachine<BaseEnemy> m_stateMachine = StateMachine(this, 3);

	void calculatePath(Vector2D goalWorld);
	bool followPath(); 

protected:
	float m_detectionRange = 250.f;

public:
	BaseEnemy(SDL_FRect _rect, float _speed, int _hp, const char* _json);

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void update(float _dt) override;
	void die() override;

	float getDetectionRange() const { return m_detectionRange; }

	friend class IdleEnemyBaseAction;
	friend class PatrolEnemyBaseAction;
	friend class RushEnemyBaseAction;
	friend class PlayerInRangeCondition;
	friend class PlayerOutOfRangeCondition;
	friend class IdleTimerExpiredCondition;
	friend class PatrolDoneCondition;
};
