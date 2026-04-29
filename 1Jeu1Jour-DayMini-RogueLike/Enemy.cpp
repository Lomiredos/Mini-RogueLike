#include "Enemy.h"
#include "EnemyAction.h"
#include "EnemyCondition.h"
#include "EnemyTransition.h"
#include "GameManager.h"


Enemy::Enemy(SDL_FRect _rect, float _speed) : Entity(_rect, _speed)
{

}

Enemy::~Enemy()
{
	delete m_Animation;
	//if (m_texture) SDL_DestroyTexture(m_texture);
}

void Enemy::reset(SDL_FRect _rect)
{
	m_rect = _rect;
	m_velocity = { 0, 0 };
	m_isDead = false;
}


void Enemy::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	//SDL_RenderCopyF(_renderer, m_texture, &textureRect, &screenRect);
}

void Enemy::update(float _dt)
{	
	Vector2D translation = m_velocity;
	
	m_rect.x += translation.x * _dt * m_speed;
	m_rect.y += translation.y * _dt * m_speed;

	m_Animation->Update(_dt);
}

void Enemy::die()
{
	m_isDead = true;
	m_velocity = { 0, 0 };
	SoundManager::getInstance().playSound("dead");
}


