#include "PathFinder.h"
#include <queue>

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
	bool visited[grid.Height][grid.Width] = { false };

	MapCell parent[grid.Height][grid.Width];

	std::queue<MapCell> frontier;

	frontier.push(start);
	visited[start.y][start.x] = true;

	while (frontier.empty() == false)
	{
		MapCell current = frontier.front();
		frontier.pop();

		if (current.x == goal.x && current.y == goal.y)
		{
			std::vector<MapCell> path;

			MapCell step = current;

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
