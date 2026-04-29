#pragma once
#include "Entity.h"
#include "StateMachine.h"
#include "SDL_image.h"
#include "AssetsManager.h"

class Player : public Entity
{
	bool m_isDead = false;
	StateMachine<Player> m_stateMachine = StateMachine<Player>(this, 2);

public:
	Player(SDL_FRect _rect, float _speed);


	void init(SDL_Renderer* _renderer) {

		setTexture(AssetsManager::getInstance().getTexture(_renderer, "TileSet", "assets/TileSet.png"));
		GetAnimator().loadFromJson("assets/JsonAnimation/player.json");
		GetAnimator().play("Idle");
	}
	void render(SDL_Renderer* _renderer, Camera _cam) override;
	void reset(SDL_FRect _rect);

	void update(float _dt) override;
	void die();
	bool isDead() const { return m_isDead; }



	friend class IdlePlayerAction;
	friend class MovePlayerAction;
};
