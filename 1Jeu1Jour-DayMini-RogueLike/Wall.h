#pragma once
#include "Entity.h"

class Wall : public Entity
{

public:
	Wall(SDL_FRect _rect) : Entity(_rect, 0) {};

	bool isStatic() const override { return true; }
};

