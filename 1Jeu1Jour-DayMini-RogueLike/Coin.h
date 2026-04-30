#pragma once
#include "Object.h"


class Coin : public Object
{
private:


public:
	Coin(SDL_FRect _rect); 

	void update(float _dt) override;

	void render(SDL_Renderer* _renderer, Camera _cam) override; 

	bool isCoin() const override { return true; }
};

