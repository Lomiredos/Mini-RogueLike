#include "MapRenderer.h"

bool MapRenderer::init(SDL_Renderer* renderer)
{
	m_texture = IMG_LoadTexture(renderer, "assets/TileSet.png");
	if (!m_texture) return false;
	SDL_SetTextureBlendMode(m_texture, SDL_BLENDMODE_BLEND);
	return true;
}

void MapRenderer::clean()
{
	if (m_texture) SDL_DestroyTexture(m_texture);
	m_texture = nullptr;
}

void MapRenderer::drawFloor(const std::vector<std::vector<Cell>>& mapDown, Camera cam, SDL_Renderer* renderer)
{
	for (size_t x = 0; x < mapDown.size(); x++) {
		for (size_t y = 0; y < mapDown[x].size(); y++) {
			if (mapDown[x][y].type == Tile::EMPTY) continue;

			SDL_Rect src = getRectFromId(mapDown[x][y].type);
			SDL_Rect dst = { (int)(x * 32) - (int)cam.x, (int)(y * 32) - (int)cam.y, 32, 32 };
			SDL_RenderCopy(renderer, m_texture, &src, &dst);
		}
	}
}

void MapRenderer::drawWalls(const std::vector<std::vector<Cell>>& mapUp, Camera cam, SDL_Renderer* renderer)
{
	for (size_t x = 0; x < mapUp.size(); x++) {
		for (size_t y = 0; y < mapUp[x].size(); y++) {
			if (mapUp[x][y].type == Tile::EMPTY) continue;

			SDL_Rect src = getRectFromId(mapUp[x][y].type);
			SDL_Rect dst = { (int)(x * 32) - (int)cam.x, (int)(y * 32) - (int)cam.y, 32, 32 };
			if (mapUp[x][y].type == Tile::WALL_TOP_LEFT) { dst.w -= 2; }
			if (mapUp[x][y].type == Tile::WALL_TOP_RIGHT) { dst.x += 2; }
			SDL_RenderCopy(renderer, m_texture, &src, &dst);
		}
	}
}

SDL_Rect MapRenderer::getRectFromId(Tile tile)
{
	switch (tile) {
		case Tile::FLOOR_1: return { 16, 64, 16, 16 };
		case Tile::FLOOR_2: return { 32, 64, 16, 16 };
		case Tile::FLOOR_3: return { 48, 64, 16, 16 };
		case Tile::FLOOR_4: return { 16, 80, 16, 16 };
		case Tile::FLOOR_5: return { 32, 80, 16, 16 };
		case Tile::FLOOR_6: return { 48, 80, 16, 16 };
		case Tile::FLOOR_7: return { 16, 96, 16, 16 };
		case Tile::FLOOR_8: return { 32, 96, 16, 16 };

		case Tile::REDFLAG:    return { 16, 32, 16, 16 };
		case Tile::BLUEFLAG:   return { 32, 32, 16, 16 };
		case Tile::GREENFLAG:  return { 16, 48, 16, 16 };
		case Tile::YELLOWFLAG: return { 32, 48, 16, 16 };


		case Tile::FLOOR_1B: return { 16, 288, 16, 16 };
		case Tile::FLOOR_2B: return { 32, 288, 16, 16 };
		case Tile::FLOOR_3B: return { 48, 288, 16, 16 };
		case Tile::FLOOR_4B: return { 16, 304, 16, 16 };
		case Tile::FLOOR_5B: return { 32, 304, 16, 16 };
		case Tile::FLOOR_6B: return { 48, 304, 16, 16 };
		case Tile::FLOOR_7B: return { 16, 320, 16, 16 };
		case Tile::FLOOR_8B: return { 32, 320, 16, 16 };


		case Tile::WALL_MID_FOUNTAIN_W:    return { 64, 16, 16, 16 };
		case Tile::WALL_MID_FOUNTAIN_L:    return { 64, 48, 16, 16 };
		case Tile::WALL_BOTTOM_FOUNTAIN_W: return { 64, 32, 16, 16 };
		case Tile::WALL_BOTTOM_FOUNTAIN_L: return { 64, 64, 16, 16 };
		case Tile::WALL_TOP_FOUNTAIN_1:    return { 64, 0 , 16, 16 };
		case Tile::WALL_TOP_FOUNTAIN_2:    return { 80, 0 , 16, 16 };
		case Tile::WALL_TOP_FOUNTAIN_3:    return { 96, 0 , 16, 16 };


		case Tile::WALL_TOP_LEFT:  return { 16,  0, 16, 16 };
		case Tile::WALL_TOP_MID:   return { 32,  0, 16, 16 };
		case Tile::WALL_TOP_RIGHT: return { 48,  0, 16, 16 };

		case Tile::WALL_MID_LEFT:  return { 16, 16, 16, 16 };
		case Tile::WALL_MID:       return { 32, 16, 16, 16 };
		case Tile::WALL_MID_RIGHT: return { 48, 16, 16, 16 };

		case Tile::WALL_OUTER_TOP_LEFT:    return {  0, 136, 16, 16 };
		case Tile::WALL_OUTER_TOP_RIGHT:   return { 16, 136, 16, 16 };
		case Tile::WALL_OUTER_MID_LEFT:    return {  0, 152, 16, 16 };
		case Tile::WALL_OUTER_MID_RIGHT:   return { 16, 152, 16, 16 };
		case Tile::WALL_OUTER_FRONT_LEFT:  return {  0, 168, 16, 16 };
		case Tile::WALL_OUTER_FRONT_RIGHT: return { 16, 168, 16, 16 };

		case Tile::WALL_EDGE_TOP_LEFT:      return { 32, 120, 16, 16 };
		case Tile::WALL_EDGE_TOP_RIGHT:     return { 48, 120, 16, 16 };
		case Tile::WALL_EDGE_MID_LEFT:      return { 32, 136, 16, 16 };
		case Tile::WALL_EDGE_MID_RIGHT:     return { 48, 136, 16, 16 };
		case Tile::WALL_EDGE_MIDDOWN_LEFT:  return { 32, 152, 16, 16 };
		case Tile::WALL_EDGE_MIDDOWN_RIGHT: return { 48, 152, 16, 16 };
		case Tile::WALL_EDGE_BOTTOM_LEFT:   return { 32, 168, 16, 16 };
		case Tile::WALL_EDGE_BOTTOM_RIGHT:  return { 48, 168, 16, 16 };

		case Tile::WALL_TSHAPE_BOTTOM_RIGHT: return { 64, 152, 16, 16 };
		case Tile::WALL_TSHAPE_BOTTOM_LEFT:  return { 80, 152, 16, 16 };
		case Tile::WALL_TSHAPE_RIGHT:        return { 64, 168, 16, 16 };
		case Tile::WALL_TSHAPE_LEFT:         return { 80, 168, 16, 16 };

		default: return { 0, 0, 0, 0 };
	}
}
