#pragma once
#include "Object.h"


class Coin : public Object
{
private:


public:
	Coin(); 

	void update(float _dt) override;

	void render(SDL_Renderer* _renderer, Camera _cam) override; 
	
	void OnPickup() override;
};

