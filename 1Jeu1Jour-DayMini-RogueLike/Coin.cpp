#include "Coin.h"
#include "AssetsManager.h"
#include "GameManager.h"
#include "SoundManager.h"

Coin::Coin() : Object({0, 0, 16, 16})
{
	setTexture(AssetsManager::getInstance().getTexture("TileSet"));
	GetAnimator().loadFromJson("assets/JsonAnimation/Coin.json");
	GetAnimator().play("Base");
	GetAnimator().ApplyScale({ 16, 16 });

	
}

void Coin::update(float _dt)
{
	GetAnimator().update(_dt, m_texture->getTexture());
}

void Coin::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	GetAnimator().draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, SDL_FLIP_NONE);


}

void Coin::OnPickup()
{
	GameManager::getInstance().addCoin(1);
	SoundManager::getInstance().playSound("PlayerTakeCoin");
	marqForDelete = true;
}
