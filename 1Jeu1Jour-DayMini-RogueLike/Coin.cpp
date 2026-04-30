#include "Coin.h"
#include "AssetsManager.h"

Coin::Coin(SDL_FRect _rect) : Object(_rect)
{
	setTexture(AssetsManager::getInstance().getTexture("TileSet"));
	GetAnimator().loadFromJson("assets/JsonAnimation/Coin.json");
	GetAnimator().play("Base");
	GetAnimator().ApplyScale({ 16, 16 });

	
}

void Coin::update(float _dt)
{
	GetAnimator().update(0.f, m_texture->getTexture());
}

void Coin::render(SDL_Renderer* _renderer, Camera _cam)
{
	SDL_FRect screenRect = m_rect;
	screenRect.x -= _cam.x;
	screenRect.y -= _cam.y;

	SDL_RendererFlip flip = (getVelocityX() < 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
	GetAnimator().draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, flip);

	/*if (m_whiteTimer > 0.f) {
		float intensity = sinf(3.14159f * (1.f - m_whiteTimer / m_whiteDuration));
		Uint8 col = (Uint8)(255 * intensity);
		SDL_SetTextureColorMod(m_texture->getTexture(), col, 0, 0);
		SDL_SetTextureBlendMode(m_texture->getTexture(), SDL_BLENDMODE_MUL);
		m_animator.draw(_renderer, m_texture->getTexture(), screenRect, m_rotation, m_rotationCenter, flip);
		SDL_SetTextureBlendMode(m_texture->getTexture(), SDL_BLENDMODE_BLEND);
		SDL_SetTextureColorMod(m_texture->getTexture(), 255, 255, 255);
	}*/
	Vector2D pos = getPosition();
	drawCircle(_renderer, pos.x, pos.y, 10);
}