#pragma once
#include "Entity.h"

#include <iostream>

class AliveEntity : public Entity
{
private:
	bool m_isDead = false;
	int m_maxHp, m_hp;


public:
	AliveEntity(SDL_FRect _rect, float _speed, int _hp) : Entity(_rect, _speed), m_maxHp(_hp), m_hp(_hp) {}
	bool isAlive() const override { return true; }
	void damage(int _amout) {
		m_hp -= _amout;
		if (m_hp < 0) {
			m_isDead = true;
			std::cout << "dead" << std::endl;
		}
	}

	void heal(int _amout) {
		m_hp = std::min(m_hp + _amout, m_maxHp);
	}
};

