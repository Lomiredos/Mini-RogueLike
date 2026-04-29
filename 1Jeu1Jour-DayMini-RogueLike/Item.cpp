#include "Item.h"

void Item::show(SDL_Renderer* _renderer, SDL_FRect _rect)
{
	m_animator.draw(_renderer, m_texture->getTexture(), _rect, 0, m_rotationCenter ,SDL_FLIP_NONE);
}
