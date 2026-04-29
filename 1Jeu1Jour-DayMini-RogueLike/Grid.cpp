#include "Grid.h"
#include <iostream>

Grid::Grid(int width, int height)
{
	Width = width / CellSize;
	Height = height / CellSize;

	blocked.resize(Height);
	for (int y = 0; y < Height; y++)
		blocked[y].resize(Width, false);
}

bool Grid::IsWalkable(int x, int y) const
{
	if (x < 0 || y < 0 || x >= Width || y >= Height)
		return false;

	return !blocked[y][x];
}

MapCell Grid::WorldToCell(Vector2D pos) const
{
	return { (int)(pos.x / CellSize),(int)(pos.y / CellSize) };
}

Vector2D Grid::CellToWorld(MapCell c) const
{
	return { c.x * CellSize + CellSize * 0.5f,
		c.y * CellSize + CellSize * 0.5f };
}
