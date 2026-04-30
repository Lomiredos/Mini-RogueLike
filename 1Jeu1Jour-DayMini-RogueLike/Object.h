#pragma once
#include "Entity.h"

class Object : public Entity
{
public:
	Object(SDL_FRect _rect) : Entity(_rect, 0) {}


	bool isObject() const override { return true; }
	virtual void OnPickup() {};
};

