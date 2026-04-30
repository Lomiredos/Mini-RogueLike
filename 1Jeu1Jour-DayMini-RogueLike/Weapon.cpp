#include "Weapon.h"
#include "InputManager.h"
#include "GameManager.h"
#include "Player.h"
#include "Coin.h"

void Weapon::update(float _dt)
{

	for (auto it = m_hitCooldowns.begin(); it != m_hitCooldowns.end(); ) {
		if (it->first->marqForDelete) {
			it = m_hitCooldowns.erase(it);
		}
		else {
			++it;
		}
	}

	if (!isEquipped) return;
	Vector2D mousePos = InputManager::getInstance().getMousePos();
	Vector2D camPos = GameManager::getInstance().getCamera().getPosition();

	Vector2D playerPos = GameManager::getInstance().getPlayer()->getPosition();
	Vector2D screenPlayerPos = playerPos - camPos;


	Vector2D dir = screenPlayerPos - mousePos;

	setPosition(playerPos, m_offSetX, m_offSetY);

	m_rotation = dir.Angle() - m_angle; //le sprite pointe vers le haut

	// cooldowns
	for (auto it = m_hitCooldowns.begin(); it != m_hitCooldowns.end(); ) {
		it->second -= _dt;
		if (it->second <= 0.f) it = m_hitCooldowns.erase(it);
		else ++it;
	}

	if (m_isMelee) {
		Player* player = GameManager::getInstance().getPlayer();

		for (Entity* e : GameManager::getInstance().getEntities()) {

				if (!e->isAlive() || e == player) continue;

				Vector2D toEnemy = e->getPosition() - playerPos;

				if (toEnemy.Length() > m_range) continue;


				float angleToEnemy = toEnemy.Angle() + 90;
				float diff = angleToEnemy - m_rotation;
				while (diff > 180.f) diff -= 360.f;
				while (diff < -180.f) diff += 360.f;
				if (std::abs(diff) > 36.f) continue;

				AliveEntity* alive = static_cast<AliveEntity*>(e);
				if (m_hitCooldowns.count(alive)) continue;
				alive->damage(m_damage);
				m_hitCooldowns[alive] = m_cooldown;

		}

	}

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
	if (!isEquipped) return;
	Weapon::update(_dt);
	if (InputManager::getInstance().IsMouseHeld(1)) {
		m_count += _dt;
		if (m_count > 1) {
			GetAnimator().play("Ready");
			GetAnimator().update(10, m_texture->getTexture());

		}
	}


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
		//SoundManager::getInstance().playSound("")
	}

}

void RedStaff::update(float _dt)
{


	if (!isEquipped) return;
	Weapon::update(_dt);
	m_rotation = 0.f;

	if (InputManager::getInstance().IsMouseReleased(1)) {
		if (GameManager::getInstance().getPlayer()->getMana() <= 0) return;

		GameManager::getInstance().getPlayer()->removeMana();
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
		SoundManager::getInstance().playSound("PlayerFireBall");
	}
}

void GreenStaff::update(float _dt)
{
	if (!isEquipped) return;
	Weapon::update(_dt);
	m_rotation = 0.f;

	if (InputManager::getInstance().IsMouseReleased(1)) {
		if (GameManager::getInstance().getPlayer()->getMana() <= 3) return;

		GameManager::getInstance().getPlayer()->removeMana();
		GameManager::getInstance().getPlayer()->removeMana();
		GameManager::getInstance().getPlayer()->removeMana();

		GameManager::getInstance().getPlayer()->heal(5);
	}
}

void GoldenSword::update(float _dt)
{
	for (auto it = m_hitCooldowns.begin(); it != m_hitCooldowns.end(); ) {
		if (it->first->marqForDelete) {
			it = m_hitCooldowns.erase(it);
		}
		else {
			++it;
		}
	}
	if (!isEquipped) return;
	Vector2D mousePos = InputManager::getInstance().getMousePos();
	Vector2D camPos = GameManager::getInstance().getCamera().getPosition();

	Vector2D playerPos = GameManager::getInstance().getPlayer()->getPosition();
	Vector2D screenPlayerPos = playerPos - camPos;


	Vector2D dir = screenPlayerPos - mousePos;

	setPosition(playerPos, m_offSetX, m_offSetY);

	m_rotation = dir.Angle() - m_angle; //le sprite pointe vers le haut

	// cooldowns
	for (auto it = m_hitCooldowns.begin(); it != m_hitCooldowns.end(); ) {
		it->second -= _dt;
		if (it->second <= 0.f) it = m_hitCooldowns.erase(it);
		else ++it;
	}

	if (m_isMelee) {
		Player* player = GameManager::getInstance().getPlayer();
		try {

			for (Entity* e : GameManager::getInstance().getEntities()) {
				if (!e->isAlive() || e == player) continue;

				Vector2D toEnemy = e->getPosition() - playerPos;
				if (toEnemy.Length() > m_range) continue;


				float angleToEnemy = toEnemy.Angle() + 90;
				float diff = angleToEnemy - m_rotation;
				while (diff > 180.f) diff -= 360.f;
				while (diff < -180.f) diff += 360.f;
				if (std::abs(diff) > 36.f) continue;

				AliveEntity* alive = static_cast<AliveEntity*>(e);
				if (m_hitCooldowns.count(alive)) continue;
				alive->damage(m_damage);
				Coin* c = GameManager::getInstance().createEntity<Coin>();
				c->setPosition(alive->getPosition());
				m_hitCooldowns[alive] = m_cooldown;
			}
		}
		catch (...) {} //fix de derniere minutes
	}

}

void GoldenKnife::update(float _dt)
{
	for (auto it = m_hitCooldowns.begin(); it != m_hitCooldowns.end(); ) {
		if (it->first->marqForDelete) {
			it = m_hitCooldowns.erase(it);
		}
		else {
			++it;
		}
	}
	if (!isEquipped) return;
	Vector2D mousePos = InputManager::getInstance().getMousePos();
	Vector2D camPos = GameManager::getInstance().getCamera().getPosition();

	Vector2D playerPos = GameManager::getInstance().getPlayer()->getPosition();
	Vector2D screenPlayerPos = playerPos - camPos;


	Vector2D dir = screenPlayerPos - mousePos;

	setPosition(playerPos, m_offSetX, m_offSetY);

	m_rotation = dir.Angle() - m_angle; //le sprite pointe vers le haut

	// cooldowns
	for (auto it = m_hitCooldowns.begin(); it != m_hitCooldowns.end(); ) {
		it->second -= _dt;
		if (it->second <= 0.f) it = m_hitCooldowns.erase(it);
		else ++it;
	}

	if (m_isMelee) {
		Player* player = GameManager::getInstance().getPlayer();
		try {

			for (Entity* e : GameManager::getInstance().getEntities()) {
				if (!e->isAlive() || e == player) continue;

				Vector2D toEnemy = e->getPosition() - playerPos;
				if (toEnemy.Length() > m_range) continue;


				float angleToEnemy = toEnemy.Angle() + 90;
				float diff = angleToEnemy - m_rotation;
				while (diff > 180.f) diff -= 360.f;
				while (diff < -180.f) diff += 360.f;
				if (std::abs(diff) > 36.f) continue;

				AliveEntity* alive = static_cast<AliveEntity*>(e);
				if (m_hitCooldowns.count(alive)) continue;
				alive->damage(m_damage);
				Coin* c = GameManager::getInstance().createEntity<Coin>();
				c->setPosition(alive->getPosition());
				m_hitCooldowns[alive] = m_cooldown;
			}
		}
		catch (...) {} //fix de derniere minutes
	}
}
