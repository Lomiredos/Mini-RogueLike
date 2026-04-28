#include "Animation.h"

Animation::Animation(int startPosX, int startPosY, int width, int heigth, int nbFrame, float delay)
{
	x = startPosX;
	y = startPosY;

	Width = width;
	Height = heigth;

	nb_frame = nbFrame;

	Delay = delay;

	currentFrame = 0;
	timer = 0;
}

void Animation::update(float deltaTime)
{
	timer += deltaTime;
	if (timer > Delay)
	{
		timer = 0;
		currentFrame++;
		currentFrame %= nb_frame;
	}
}

void Animation::draw(SDL_Renderer* m_renderer, SDL_Texture* m_texture, SDL_FRect destination)
{
	const SDL_Rect textureRect = { (x+Width)*currentFrame, y, Width, Height };
	SDL_RenderCopyF(m_renderer, m_texture, &textureRect, &destination);
}
