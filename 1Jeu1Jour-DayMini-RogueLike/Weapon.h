#pragma once
#include "Item.h"
#include "Projectile.h"
#include "AliveEntity.h"
#include <unordered_map>

class Weapon : public Item
{
protected:
	float m_offSetX = 0;
	float m_offSetY = 0;
	int   m_angle   = 90;
	bool  m_isMelee = true;
	float m_range   = 48.f;
	std::unordered_map<AliveEntity*, float> m_hitCooldowns;


public:
	Weapon(SDL_FRect _rect, const char* _json) : Item(_rect, _json) { m_rotationCenter = { m_rect.w / 2, m_rect.h }; }


	void update(float _dt) override;

	void render(SDL_Renderer* _renderer, Camera _cam) override;
	
	float getRange() const { return m_range; }

	bool isWeapon()const override { return true; }

};


//##TODO set Range for All Weapon

class Arrow : public ProjectilePerfo {
public:
	Arrow(SDL_FRect _rect, float _speed, float _rotation, Vector2D _velocity) : ProjectilePerfo(_rect, _speed, _rotation, _velocity, "assets/JsonAnimation/Arrow.json") { }
};

class FireBall : public Projectile {
public:
	FireBall(SDL_FRect _rect, float _speed, float _rotation, Vector2D _velocity) : Projectile(_rect, _speed, _rotation, _velocity, "assets/JsonAnimation/FireBall.json") { }
};

class Axe : public Weapon {
public:
	Axe() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Axe.json") {}
};
class Bow : public Weapon {
private:
	float m_count = 0;
public:
	Bow() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Bow.json") { m_rotationCenter = { 0, m_rect.h / 2 }; m_offSetX = 0, m_offSetY = -0.45f; m_angle = 180; m_isMelee = false; m_range = 0; }

	void update(float _dt) override;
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
	RedStaff() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/RedStaff.json") { m_offSetX = 0, m_offSetY = -0.45f; m_angle = 180; m_isMelee = false; m_range = 0; }

	void update(float _dt) override;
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
	Sword() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Sword.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; }
};
class Sword2 : public Weapon {
public:
	Sword2() : Weapon({ 0, 0, 16, 32 }, "assets/JsonAnimation/Sword2.json") {}
};
class LoveSword : public Weapon {
public:
	LoveSword() : Weapon({ 0, 0,64, 128}, "assets/JsonAnimation/LoveSword.json") { m_offSetX = -0.6f, m_offSetY = -0.85f; m_range = 100.f; }
};