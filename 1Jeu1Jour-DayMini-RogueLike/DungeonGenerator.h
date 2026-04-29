#pragma once
#include <SDL.h>
#include <vector>
#include <random>
#include <utility>
#include "Utils.h"
#include "Vector2D.h"

struct RoomInfo
{
	SDL_FRect rect;   
	int family; 
};

struct TunnelInfo {
	SDL_FRect rect;
	int type;
};

class DungeonGenerator
{
public:

	Vector2D generate(
		std::vector<std::vector<Cell>>& mapDown,
		std::vector<std::vector<Cell>>& mapUp,
		std::mt19937& rng,
		std::vector<RoomInfo>& outRooms
	);

private:
	std::vector<std::vector<Cell>>* m_mapDown = nullptr;
	std::vector<std::vector<Cell>>* m_mapUp   = nullptr;
	std::mt19937*                   m_rng     = nullptr;

	std::vector<RoomInfo> m_rooms;
	std::vector<TunnelInfo> m_tunnels;

	void createMaze(int posX, int posY);
	void createRoom(SDL_FRect rect, bool first);
	void createTunnel(SDL_FRect rect, float anchorX, float anchorY);
	void createIntersection(SDL_FRect rect);
	void createRect(SDL_FRect rect);

	int  countWalkableSize();
	void countAdj(int x, int y, std::vector<std::pair<int, int>>& visited);
	void placeDeco();

};
