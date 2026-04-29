#include "Player.h"
#include "InputManager.h"
#include "SoundManager.h"

#include "PlayerAction.h"
#include "PlayerCondition.h"

Player::Player(SDL_FRect _rect, float _speed, int _hp) : AliveEntity(_rect, _speed, _hp)
{
	setTexture(AssetsManager::getInstance().getTexture("TileSet"));
	GetAnimator().loadFromJson("assets/JsonAnimation/player.json");
	GetAnimator().play("Idle");



	//juste deux state pour le player
	IdlePlayerAction* idle = m_stateMachine.CreateAction<IdlePlayerAction>(0);
	MovingPlayerAction* walk = m_stateMachine.CreateAction<MovingPlayerAction>(1);
	m_stateMachine.SetState(0);


	//Idle condition
	{
		//to Walk
		auto transition = idle->CreateTransition(1);
		transition->AddCondition<IsPlayerMoving>(true);

	}

	//Walk condition
	{
		//to Idle
		auto transition = walk->CreateTransition(0);
		transition->AddCondition<IsPlayerMoving>(false);

	}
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

	m_animator.update(_dt, m_texture->getTexture());
	m_stateMachine.Update(_dt);
}

void Player::render(SDL_Renderer* _renderer, Camera _cam)
{

	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;
	m_animator.draw(_renderer, m_texture->getTexture(), screenRect,m_rotation, m_rotationCenter, (getVelocityX() < 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE));

}
