#include "PathFinder.h"
#include <queue>

#include <iostream>

PathFinder* PathFinder::instance = nullptr;

PathFinder* PathFinder::getInstance()
{
	if (instance == nullptr)
		instance = new PathFinder();

	return instance;
}

int direction[8][2] =
{
	{1,0},
	{-1,0},
	{0,1},
	{0,-1},

	{1,1},
	{1,-1},
	{-1,1},
	{-1,-1}
};

std::vector<MapCell> PathFinder::FindPath(const Grid& grid, MapCell start, MapCell goal)
{

	std::vector<std::vector<bool>> visited(grid.Height,
		std::vector<bool>(grid.Width, false)
	);

	std::vector<std::vector<MapCell>> parent(grid.Height,
		std::vector<MapCell>(grid.Width, { -1, -1 }));

	std::queue<MapCell> frontier;

	frontier.push(start);
	visited[start.y][start.x] = true;

	while (frontier.empty() == false)
	{
		MapCell current = frontier.front();
		frontier.pop();

		if (current.x == goal.x && current.y == goal.y)
		{
			//std::cout << "GOAL FOUND\n";

			std::vector<MapCell> path;

			MapCell step = current;

			//std::cout << "Current :" << current.x << "," << current.y << "\n";

			while (!(step.x == start.x && step.y == start.y))
			{
				path.push_back(step);
				step = parent[step.y][step.x];
			}
			path.push_back(start);
			std::reverse(path.begin(), path.end());

			return path;
		}
		for (auto& d : direction)
		{
			int nx = current.x + d[0];
			int ny = current.y + d[1];
			//std::cout << "Testing: " << nx << "," << ny << "\n";

			if (nx < 0 || ny < 0 || nx >= grid.Width || ny >= grid.Height)
			{
				//std::cout << "OUT OF BOUNDS\n";
				continue;
			}

			/*std::cout << "Walkable = "
				<< grid.IsWalkable(nx, ny)
				<< "\n";
				*/
			if (!grid.IsWalkable(nx, ny))
				continue;

			if (visited[ny][nx])
				continue;

			visited[ny][nx] = true;
			parent[ny][nx] = current;
			frontier.push({ nx,ny });
		}
	}

	return {};
}
