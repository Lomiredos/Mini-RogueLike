#pragma once
#include "Entity.h"
class Item : public Entity
{

public:
	Item(SDL_FRect _rect, float _speed) : Entity(_rect, _speed) {}

};

