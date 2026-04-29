#include "Grid.h"

bool Grid::IsWalkable(int x, int y) const
{
	if (x < 0 || y < 0 || x >= Width || y >= Height)
		return false;

	return true;
}

MapCell Grid::WorldToCell(float x, float y) const
{
	return { (int)(x / CellSize),(int)(y / CellSize) };
}

Vector2D Grid::CellToWorld(MapCell c) const
{
	return {(float) c.x * CellSize + CellSize / 2,(float)c.y * CellSize + CellSize / 2 };
}
