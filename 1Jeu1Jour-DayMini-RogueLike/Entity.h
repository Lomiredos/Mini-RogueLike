#pragma once
#include <SDL.h>
#include "Vector2D.h"
#include "Utils.h"
#include <memory>
#include "Animator.h"
#include "Texture.h"

class Entity
{
protected:
	SDL_FRect m_rect;
	SDL_FPoint m_rotationCenter;
	Vector2D m_velocity;
	float m_rotation = 0;
	float m_speed;
	float m_stunTimer     = 0.f;
	float m_whiteTimer    = 0.f;
	float m_whiteDuration = 1.f;
	std::shared_ptr<Texture> m_texture = nullptr;
	Animator m_animator;

public:
	bool marqForDelete = false;

	Entity(SDL_FRect _rect, float _speed) : m_rect(_rect), m_speed(_speed), m_rotationCenter({ m_rect.w / 2, m_rect.h / 2 }) {};


	//FONC A OVERRIDE
	virtual ~Entity() = default;
	virtual void update (float _dt);
	virtual void render(SDL_Renderer* _renderer, Camera _cam);
	virtual bool isStatic() const { return false; }


	//POS
	void setPosition(Vector2D _pos, float _anchorX = 0.5f, float _anchorY = 0.5f);
	Vector2D getPosition(float _anchorX = 0.5f, float _anchorY = 0.5f);


	//VEL
	void addVelocity(Vector2D _vel);
	void setVelocity(Vector2D _vel) {if (m_stunTimer <= 0) m_velocity = _vel; }
	Vector2D getVelocity() const { return m_velocity; }
	
	void setVelocityX(float _vel) { if (m_stunTimer <= 0)m_velocity.x = _vel; }
	float getVelocityX() { return m_velocity.x; }

	void setVelocityY(float _vel) { if (m_stunTimer <= 0) m_velocity.y = _vel; }
	float getVelocityY() { return m_velocity.y;}


	void Stun(float _time) { m_stunTimer = _time; }
	void setRotation(int _rot) { m_rotation = _rot; }


	//GET
	SDL_FRect getRect() const { return m_rect; }
	float getSpeed() const { return m_speed; }
	virtual bool isItem() const { return false; }
	virtual bool isProjectile() const { return false; }
	virtual bool isPerforant() const { return false; }
	virtual bool isAlive() const { return false; }
	virtual bool isWeapon() const { return false; }
	virtual bool isPlayer() const { return false;  }
	virtual bool isObject() const { return false;  }



	//GENERAL
	void correctPos(Vector2D _bounds);
	bool collision(SDL_FRect other);
	void setTexture(std::shared_ptr<Texture> _tex) { m_texture = _tex; }
	Animator& GetAnimator() { return m_animator; }

};

