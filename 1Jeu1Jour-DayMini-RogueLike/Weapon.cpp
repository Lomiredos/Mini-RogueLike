#include "Weapon.h"
#include "InputManager.h"
#include "GameManager.h"
#include "Player.h"

void Weapon::update(float _dt)
{
	Vector2D mousePos = InputManager::getInstance().getMousePos();
	Vector2D camPos = GameManager::getInstance().getCamera().getPosition();

	Vector2D playerPos = GameManager::getInstance().getPlayer()->getPosition();
	Vector2D screenPlayerPos = playerPos - camPos;
	

	Vector2D dir = screenPlayerPos - mousePos;

	setPosition(playerPos, -0.6, -0.8);

	m_rotation = dir.Angle() - 90; //le sprite pointe vers le haut

}

void Weapon::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;


	m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, SDL_FLIP_NONE);


}
