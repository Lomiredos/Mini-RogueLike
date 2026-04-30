#pragma once
#include "Entity.h"
#include "AssetsManager.h"
class Item : public Entity
{

public:
	bool isEquipped = false;


	Item(SDL_FRect _rect, const char* _json) : Entity(_rect, 0.f) {
		setTexture(AssetsManager::getInstance().getTexture("TileSet"));
		GetAnimator().loadFromJson(_json);
		GetAnimator().play("Base");
		GetAnimator().update(10, m_texture->getTexture());
	}

	void show(SDL_Renderer* _renderer, SDL_FRect _rect);

	void render(SDL_Renderer* _renderer, Camera _cam) override {
		SDL_FRect screenRect = m_rect;
		screenRect.x -= _cam.x;
		screenRect.y -= _cam.y;
		m_animator.draw(_renderer, m_texture->getTexture(), screenRect, 0, m_rotationCenter, SDL_FLIP_NONE);
	}

	bool isItem() const override { return true; }

	virtual const char* typeName() const = 0;
};