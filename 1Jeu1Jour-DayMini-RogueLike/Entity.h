#pragma once
#include <SDL.h>
#include "Vector2D.h"
#include "Utils.h"

class Entity
{
protected:
	SDL_FRect m_rect;
	Vector2D m_velocity;
	float m_speed;
	SDL_Texture* m_texture = nullptr;

public:

	Entity(SDL_FRect _rect, float _speed) : m_rect(_rect), m_speed(_speed) {};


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
	void setVelocity(Vector2D _vel) { m_velocity = _vel; }
	Vector2D getVelocity() const { return m_velocity; }
	
	void setVelocityX(float _vel) { m_velocity.x = _vel; }
	float getVelocityX() { return m_velocity.x; }

	void setVelocityY(float _vel) { m_velocity.y = _vel; }
	float getVelocityY() { return m_velocity.y;}

	//GET
	SDL_FRect getRect() const { return m_rect; }
	float getSpeed() const { return m_speed; }

	//GENERAL
	void correctPos(Vector2D _bounds);
	bool collision(SDL_FRect other);

};

