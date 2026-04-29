#include "Entity.h"
#include <iostream>

#include "Utils.h"

void Entity::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;
	SDL_RenderDrawRectF(_renderer, &screenRect);
}

void Entity::setPosition(Vector2D _pos, float _anchorX, float _anchorY)
{
	Vector2D position = _pos + Vector2D(m_rect.w * _anchorX, m_rect.h * _anchorY);
	m_rect.x = position.x;
	m_rect.y = position.y;
}

Vector2D Entity::getPosition(float _anchorX, float _anchorY)
{
	return Vector2D(m_rect.x + m_rect.w * _anchorX, m_rect.y + m_rect.h * _anchorY);
}

void Entity::addVelocity(Vector2D _vel)
{
	m_velocity += _vel;
}

void Entity::correctPos(Vector2D _bounds)
{

	if (m_rect.x < 0 && m_velocity.x < 0) m_velocity.x *= -1;
	if (m_rect.x + m_rect.w > _bounds.x && m_velocity.x > 0) m_velocity.x *= -1;
	if (m_rect.y < 0 && m_velocity.y < 0) m_velocity.y *= -1;
	if (m_rect.y + m_rect.h > _bounds.y && m_velocity.y > 0) m_velocity.y *= -1;

	if (m_rect.x + m_rect.w < 0
		|| m_rect.x > _bounds.x
		|| m_rect.y + m_rect.h < 0
		|| m_rect.y > _bounds.y) setPosition({ 0, 0 });

}

bool Entity::collision(SDL_FRect other)
{
	return (other.x < m_rect.x + m_rect.w &&
		other.x + other.w > m_rect.x &&
		other.y < m_rect.y + m_rect.h &&
		other.y + other.h > m_rect.y);
}

void Entity::update(float _dt) {

	if (m_whiteTimer > 0.f) m_whiteTimer -= _dt;

	Vector2D translation = m_velocity;

	m_rect.x += translation.x * _dt * m_speed;
	m_rect.y += translation.y * _dt * m_speed;

}