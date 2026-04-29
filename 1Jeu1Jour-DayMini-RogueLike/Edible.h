#pragma once
#include "Item.h"
#include "InputManager.h"

class Edible : public Item
{
public:
	Edible(SDL_FRect _rect, const char* _json) : Item(_rect, _json) {}

	void update(float _dt) override {
		if (!isEquipped) return;
		if (InputManager::getInstance().IsMouseDown(3)) {
			onUse();
			marqForDelete = true;
		}
	}

	virtual void onUse() = 0;
};


class SmallHealPotion : public Edible {
public:
	SmallHealPotion() : Edible({ 0, 0, 32, 32 }, "assets/JsonAnimation/SmallHealPotion.json") {}
	void onUse() override;
};

class BigHealPotion : public Edible {
public:
	BigHealPotion() : Edible({ 0, 0, 48, 48 }, "assets/JsonAnimation/BigHealPotion.json") {}
	void onUse() override;
};

class SmallManaPotion : public Edible {
public:
	SmallManaPotion() : Edible({ 0, 0, 32, 32 }, "assets/JsonAnimation/SmallManaPotion.json") {}
	void onUse() override;
};

class BigManaPotion : public Edible {
public:
	BigManaPotion() : Edible({ 0, 0, 48, 48 }, "assets/JsonAnimation/BigManaPotion.json") {}
	void onUse() override;
};
