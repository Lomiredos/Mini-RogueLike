#pragma once
#include "Entity.h"
#include "AssetsManager.h"
class Item : public Entity
{

public:
	Item(SDL_FRect _rect, const char* _json) : Entity(_rect, 0.f) {
		setTexture(AssetsManager::getInstance().getTexture("TileSet"));
		GetAnimator().loadFromJson(_json);
		GetAnimator().play("Base");
		GetAnimator().update(10, m_texture->getTexture());
	}

	void show(SDL_Renderer* _renderer, SDL_FRect _rect);

	bool isItem() const override { return true; }
};

