#pragma once
#include <SDL.h>
#include <SDL_image.h>
#include <vector>
#include "Utils.h"

class MapRenderer
{
public:
	bool init(SDL_Renderer* renderer);
	void clean();
	void drawFloor(const std::vector<std::vector<Cell>>& mapDown, Camera cam, SDL_Renderer* renderer);
	void drawWalls(const std::vector<std::vector<Cell>>& mapUp,  Camera cam, SDL_Renderer* renderer);

private:
	SDL_Texture* m_texture = nullptr;
	SDL_Rect getRectFromId(Tile tile);
};
