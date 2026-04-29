#pragma once
#include "Entity.h"
#include "AliveEntity.h"
#include "AssetsManager.h"
class Projectile : public Entity
{
private:
	std::vector<AliveEntity*> m_hits;


public:
	Projectile(SDL_FRect _rect, float _speed, float _rotation, Vector2D _velocity, const char* _json) : Entity(_rect, _speed) {
		m_rotation = _rotation;
		setVelocity(_velocity);
		setTexture(AssetsManager::getInstance().getTexture("TileSet"));
		GetAnimator().loadFromJson(_json);
		GetAnimator().play("Base");
		GetAnimator().update(10, m_texture->getTexture());
	}

	void Hit(AliveEntity* _entity) {
		for (AliveEntity* a : m_hits) {
			if (a == _entity) return; //no double hit
		}
		_entity->damage(1);
		m_hits.push_back(_entity);
	}

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	bool isProjectile()const override { return true; }

	void Add(AliveEntity* a) {
		m_hits.push_back(a);
	}

	virtual void OnHit() {};
};


class ProjectilePerfo : public Projectile {
public:
	ProjectilePerfo(SDL_FRect _rect, float _speed, float _rotation, Vector2D _velocity, const char* _json) : Projectile(_rect, _speed, _rotation, _velocity, _json) {}
	bool isPerforant()const override { return true; }
};
