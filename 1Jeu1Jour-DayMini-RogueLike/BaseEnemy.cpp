#include "BaseEnemy.h"
#include "EnemyAction.h"
#include "EnemyCondition.h"
#include "GameManager.h"

void BaseEnemy::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, (getVelocityX() < 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE));
	
}

void BaseEnemy::update(float _dt)
{	
	Vector2D translation = m_velocity;
	
	m_rect.x += translation.x * _dt * m_speed;
	m_rect.y += translation.y * _dt * m_speed;

	m_animator.update(_dt, m_texture->getTexture());
	m_stateMachine.Update(_dt);
}

void BaseEnemy::die()
{
	//##TODO :
	//pop piece: later
	//bruit de mort: SoundsManager::getInstance().playSound(XDead.wav);
	//particule : cree une classe particule, pas de collision, juste un rect, aec un life time, et en faire pop plein avec vel aléatoir, dir aléatoir, rotation aléatoire -> ajouter un float ration a entity et modifier le draw de l'animator  
}


