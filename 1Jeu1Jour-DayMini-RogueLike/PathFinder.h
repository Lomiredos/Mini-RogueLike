#pragma once
#include "Grid.h"
#include <vector>

class PathFinder
{
	PathFinder() {}
	static PathFinder* instance;
public:
	static PathFinder* getInstance();
	std::vector<MapCell> FindPath(const Grid& grid, MapCell start, MapCell goal);
};

