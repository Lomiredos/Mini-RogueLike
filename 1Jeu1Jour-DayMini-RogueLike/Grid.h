#pragma once
#include "Vector2D.h"
#include <vector>

struct MapCell
{
	int x;
	int y;
};

class Grid
{
public:
	int Width;
	int Height;
	float CellSize = 16;

	Grid(int width, int height);

	std::vector<std::vector<bool>> blocked;
	bool IsWalkable(int x, int y) const;
	MapCell WorldToCell(Vector2D pos) const;
	Vector2D CellToWorld(MapCell c) const;

};

