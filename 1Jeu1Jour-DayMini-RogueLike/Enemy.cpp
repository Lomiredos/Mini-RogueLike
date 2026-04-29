#include "Enemy.h"
#include "EnemyAction.h"
#include "EnemyCondition.h"
#include "EnemyTransition.h"
#include "GameManager.h"


Enemy::Enemy(SDL_FRect _rect, float _speed) : Entity(_rect, _speed)
{
	m_Animation = new StateMachine<Enemy>(this, 3);

	IdleEnemyAction* idle = m_Animation->CreateAction<IdleEnemyAction>(1);
	auto PlayerGoRun = idle->CreateTransition(1);
	PlayerGoRun->AddCondition<EnemieStopMovingCondition>(1);

	/*MoveEnemyAction* walk = m_Animation->CreateAction<MoveEnemyAction>(2);
	auto PlayerGoIdle = walk->CreateTransition(1);
	PlayerGoIdle->AddCondition<EnemieMovingCondition>(1);*/


	m_Animation->SetState(2);

	m_texture = IMG_LoadTexture(GameManager::getInstance().getRenderer(), "assets/TileSet.png");

	if (m_texture == NULL) _ASSERT(false);

}

Enemy::~Enemy()
{
}

void Enemy::render(SDL_Renderer* _renderer, Camera _cam)
{
}

void Enemy::update(float _dt)
{
}

void Enemy::die()
{
	m_isDead = true;
	m_velocity = { 0, 0 };
	SoundManager::getInstance().playSound("dead");
}


