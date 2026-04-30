#pragma once
#include "Entity.h"
#include <iostream>

class AliveEntity : public Entity
{
protected:
	int m_maxHp, m_hp;


public:
	AliveEntity(SDL_FRect _rect, float _speed, int _hp) : Entity(_rect, _speed), m_maxHp(_hp), m_hp(_hp) {}
	bool isAlive() const override { return true; }
	virtual void damage(int _amout) {
		m_hp -= _amout;
		m_whiteDuration = 0.3f;
		m_whiteTimer    = m_whiteDuration;
		if (m_hp <= 0) {
			marqForDelete = true;
			die();
		}
	}

	void heal(int _amout) {
		m_hp = std::min(m_hp + _amout, m_maxHp);
	}
	
	int getHp()const { return m_hp; }
	int getMaxHp()const { return m_maxHp; }


	virtual void die() = 0;
};

