#include "Player.h"
#include "InputManager.h"
#include "SoundManager.h"

#include "PlayerTransition.h"
#include "PlayerAction.h"
#include "PlayerCondition.h"

Player::Player(SDL_FRect _rect, float _speed) : Entity(_rect, _speed)
{
	m_Animation = new StateMachine<Player>(this, 3);

	IdlePlayerAction* idle = m_Animation->CreateAction<IdlePlayerAction>(1);
	auto PlayerGoIdle = idle->CreateTransition(1);
	PlayerGoIdle->AddCondition<PlayerStopMovingCondition>(1);

	MovePlayerAction* walk = m_Animation->CreateAction<MovePlayerAction>(2);
	auto PlayerGoRun = walk->CreateTransition(1);
	PlayerGoRun->AddCondition<PlayerMovingCondition>(1);


	m_Animation->SetState(2);

	m_texture = IMG_LoadTexture(GameManager::getInstance().getRenderer(), "assets/TileSet.png");

	if (m_texture == NULL) _ASSERT(false);
}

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

void Player::update(float _dt)
{
	Vector2D translation = m_velocity;

	m_rect.x += translation.x * _dt * m_speed;
	m_rect.y += translation.y * _dt * m_speed;

	 m_Animation->Update(_dt);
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


	SDL_RenderCopyF(_renderer, m_texture, &textureRect, &screenRect);

}
