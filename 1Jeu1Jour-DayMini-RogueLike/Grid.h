#pragma once
#include "Vector2D.h"

struct MapCell
{
	int x;
	int y;
};

class Grid
{
public:
	static const int Width = 32;
	static const int Height = 32;
	float CellSize = 16;

	bool blocked[Height][Width];

	bool IsWalkable(int x, int y) const;

	MapCell WorldToCell(float x, float y) const;
	
	Vector2D CellToWorld(MapCell c) const;
};

