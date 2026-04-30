#include "Player.h"
#include <cmath>
#include "InputManager.h"
#include "SoundManager.h"

#include "PlayerAction.h"
#include "PlayerCondition.h"

Player::Player(SDL_FRect _rect, float _speed, int _hp, int _mana, const char* _json) : AliveEntity(_rect, _speed, _hp) , m_maxMana(_mana), m_mana(_mana)
{
	setTexture(AssetsManager::getInstance().getTexture("TileSet"));
	GetAnimator().loadFromJson(_json);
	GetAnimator().play("Idle");
	GetAnimator().ApplyScale({ 32.f, 56.f });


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
	SoundManager::getInstance().playSound("PlayerDeath");
}

void Player::damage(int _amout)
{
	SoundManager::getInstance().playSound("PLayerHit");
	m_hp -= _amout;
	m_whiteDuration = 0.3f;
	m_whiteTimer = m_whiteDuration;
	if (m_hp <= 0) {
		marqForDelete = true;
		die();
	}
}

void Player::reset(SDL_FRect _rect)
{
	m_rect = _rect;
	m_velocity = { 0, 0 };
	m_isDead = false;
}


void Player::update(float _dt)
{
	if (m_whiteTimer > 0.f) m_whiteTimer -= _dt;
	if (m_stunTimer > 0.f) m_stunTimer -= _dt;

	m_mana = std::min((m_mana + _dt), (float)m_maxMana);

	Vector2D translation = m_velocity;

	m_rect.x += translation.x * _dt * m_speed;
	m_rect.y += translation.y * _dt * m_speed;

	SoundManager::getInstance().playSound("PlayerWalk", 1);

	m_animator.update(_dt, m_texture->getTexture());
	m_stateMachine.Update(_dt);
}

void Player::render(SDL_Renderer* _renderer, Camera _cam)
{

	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;
	SDL_RendererFlip flip = (getVelocityX() < 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
	m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, flip);

	if (m_whiteTimer > 0.f) {
		float intensity = sinf(3.14159f * (1.f - m_whiteTimer / m_whiteDuration));
		Uint8 col = (Uint8)(255 * intensity);
		SDL_SetTextureColorMod(m_texture->getTexture(), col, 0, 0);
		SDL_SetTextureBlendMode(m_texture->getTexture(), SDL_BLENDMODE_ADD);
		m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, flip);
		SDL_SetTextureBlendMode(m_texture->getTexture(), SDL_BLENDMODE_BLEND);
		SDL_SetTextureColorMod(m_texture->getTexture(), 255, 255, 255);
	}

}
