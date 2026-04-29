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

	setPosition(playerPos, m_offSetX, m_offSetY);

	m_rotation = dir.Angle() - m_angle; //le sprite pointe vers le haut

}

void Weapon::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, SDL_FLIP_NONE);


}

void Bow::update(float _dt)
{

	Weapon::update(_dt);
	if (InputManager::getInstance().IsMouseHeld(1)) m_count += _dt;


	if (InputManager::getInstance().IsMouseDown(1)) {
		GetAnimator().play("Used");
		GetAnimator().update(10, m_texture->getTexture());
	}
	if (InputManager::getInstance().IsMouseReleased(1)) {
		GetAnimator().play("Base");
		GetAnimator().update(10, m_texture->getTexture());
		if (m_count < 1) {
			m_count = 0;
			return;
		}
		SDL_FRect rect = m_rect;
		Vector2D mousePos = InputManager::getInstance().getMousePos();
		Vector2D camPos = GameManager::getInstance().getCamera().getPosition();
		Player* player = GameManager::getInstance().getPlayer();
		Vector2D playerPos = player->getPosition();
		Vector2D screenPlayerPos = playerPos - camPos;


		Vector2D dir = mousePos - screenPlayerPos;
		Arrow* a = GameManager::getInstance().createEntity<Arrow>(rect, std::min(4000, int(m_count) * 500), m_rotation + 90, dir.Normalized());
		a->Add(player);
		m_count = 0.f;
	}

}

void RedStaff::update(float _dt)
{

	Weapon::update(_dt);
	m_rotation = 0.f;

	if (InputManager::getInstance().IsMouseReleased(1)) {

		SDL_FRect rect = m_rect;
		rect.w = 16;
		rect.h = 16;
		Vector2D mousePos = InputManager::getInstance().getMousePos();
		Vector2D camPos = GameManager::getInstance().getCamera().getPosition();
		Player* player = GameManager::getInstance().getPlayer();
		Vector2D playerPos = player->getPosition();
		Vector2D screenPlayerPos = playerPos - camPos;


		Vector2D dir = mousePos - screenPlayerPos;
		FireBall* a = GameManager::getInstance().createEntity<FireBall>(rect, 400, m_rotation + 90, dir.Normalized());
		a->Add(player);
	}
}
