#pragma once
#include "Item.h"
class Weapon : public Item
{
public:
	Weapon(SDL_FRect _rect, const char* _json) : Item(_rect, _json) { m_rotationCenter = { m_rect.w / 2, m_rect.h }; }


	void update(float _dt) override;

	void render(SDL_Renderer* _renderer, Camera _cam) override;

};




class Arrow : public Weapon {
public:
	Arrow() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Arrow.json") {}
};
class Axe : public Weapon {
public:
	Axe() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Axe.json") {}
};
class Bow : public Weapon {
public:
	Bow() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Bow.json") { m_rotationCenter = { m_rect.w / 2, m_rect.h / 2 }; }
};
class Club : public Weapon {
public:
	Club() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Club.json") {}
};
class DoubleAxe : public Weapon {
public:
	DoubleAxe() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/DoubleAxe.json") {}
};
class FatSword : public Weapon {
public:
	FatSword() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/FatSword.json") {}
};
class GoldenKnife : public Weapon {
public:
	GoldenKnife() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/GoldenKnife.json") {}
};
class GoldenSword : public Weapon {
public:
	GoldenSword() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/GoldenSword.json") {}
};
class GreenStaff : public Weapon {
public:
	GreenStaff() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/GreenStaff.json") {}
};
class Hammer : public Weapon {
public:
	Hammer() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Hammer.json") {}
};
class Knife : public Weapon {
public:
	Knife() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Knife.json") {}
};
class Mass : public Weapon {
public:
	Mass() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Mass.json") {}
};
class NiceSword : public Weapon {
public:
	NiceSword() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/NiceSword.json") {}
};
class RedStaff : public Weapon {
public:
	RedStaff() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/RedStaff.json") {}
};
class RustedSword : public Weapon {
public:
	RustedSword() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/RustedSword.json") { }

};
class SilverBigSword : public Weapon {
public:
	SilverBigSword() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/SilverBigSword.json") {}
};
class SilverButtonKnife : public Weapon {
public:
	SilverButtonKnife() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/SilverButtonKnife.json") {}
};
class SilverRapier : public Weapon {
public:
	SilverRapier() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/SilverRapier.json") { }
};
class SilverSword : public Weapon {
public:
	SilverSword() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/SilverSword.json") { }
};
class Spear : public Weapon {
public:
	Spear() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Spear.json") {}
};
class Sword : public Weapon {
public:
	Sword() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Sword.json") { }
};
class Sword2 : public Weapon {
public:
	Sword2() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Sword2.json") {}
};