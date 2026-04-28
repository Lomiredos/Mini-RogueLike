#pragma once
#include "SDL_image.h"

struct Animation
{
	int x, y;
	int Width, Height;

	int currentFrame;
	int nb_frame;
	float timer;
	float Delay;

	Animation(int startPosX, int startPosY, int width, int heigth, int nbFrame, float delay);
	SDL_Rect update(float deltaTime);
	void draw(SDL_Renderer* m_renderer, SDL_Texture* m_texture, SDL_FRect destination);
};

