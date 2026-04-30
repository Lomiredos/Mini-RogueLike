#pragma once
#include "AliveEntity.h"
#include "StateMachine.h"
#include "SDL_image.h"
#include "AssetsManager.h"

class Player : public AliveEntity
{
	bool m_isDead = false;
	StateMachine<Player> m_stateMachine = StateMachine<Player>(this, 2);

	int m_maxMana;
	float m_mana;

public:
	Player(SDL_FRect _rect, float _speed, int _hp, int _mana, const char* _json);

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void reset(SDL_FRect _rect);

	void update(float _dt) override;
	void die();
	bool isDead() const { return m_isDead; }

	void damage(int _amout) override;


	int getMana() const { return m_mana; }
	int getMaxMana() const { return (int)m_maxMana; }
	bool isPlayer() const override{ return true; }

	void removeMana() { m_mana--; }
	void addMana(int _amout) { m_mana = std::min(m_mana + _amout, (float)m_maxMana); }

	friend class IdlePlayerAction;
	friend class MovePlayerAction;
};
