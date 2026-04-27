#include "Player.h"
#include "InputManager.h"
#include "SoundManager.h"

void Player::die()
{
	m_isDead = true;
	m_velocity = { 0, 0 };
	SoundManager::getInstance().playSound("dead");
}

void Player::reset(SDL_FRect _rect)
{
	m_rect = _rect;
	m_velocity = { 0, 0 };
	m_isDead = false;
}


void Player::render(SDL_Renderer* _renderer, Camera _cam)
{

	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	//carre bleu rond blanc
	SDL_SetRenderDrawColor(_renderer, 60, 140, 220, 255);
	SDL_RenderFillRectF(_renderer, &screenRect);
	SDL_SetRenderDrawColor(_renderer, 255, 255, 255, 255);
	SDL_RenderDrawRectF(_renderer, &screenRect);
}
