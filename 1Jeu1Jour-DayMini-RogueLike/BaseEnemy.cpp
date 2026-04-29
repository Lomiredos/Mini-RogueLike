#include "BaseEnemy.h"
#include <cmath>
#include "EnemyAction.h"
#include "EnemyCondition.h"
#include "GameManager.h"

void BaseEnemy::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	SDL_RendererFlip flip = (getVelocityX() < 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
	m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, flip);

	if (m_whiteTimer > 0.f) {
		float intensity = sinf(3.14159f * (1.f - m_whiteTimer / m_whiteDuration));
		Uint8 col = (Uint8)(255 * intensity);
		SDL_SetTextureColorMod(m_texture->getTexture(), col, col, col);
		SDL_SetTextureBlendMode(m_texture->getTexture(), SDL_BLENDMODE_ADD);
		m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, flip);
		SDL_SetTextureBlendMode(m_texture->getTexture(), SDL_BLENDMODE_BLEND);
		SDL_SetTextureColorMod(m_texture->getTexture(), 255, 255, 255);
	}

}

void BaseEnemy::update(float _dt)
{
	if (m_whiteTimer > 0.f) m_whiteTimer -= _dt;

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
	//particule : cree une classe particule, pas de collision, juste un rect, aec un life time, et en faire pop plein avec vel al�atoir, dir al�atoir, rotation al�atoire -> ajouter un float ration a entity et modifier le draw de l'animator  
}


