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
	int   m_angle = 90;
	bool  m_isMelee = true;
	float m_range = 48.f;
	int m_damage = 1;
	float m_cooldown = 0.5f;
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
	Arrow(SDL_FRect _rect, float _speed, float _rotation, Vector2D _velocity) : ProjectilePerfo(_rect, _speed, _rotation, _velocity, "assets/JsonAnimation/Arrow.json") {}
};

class FireBall : public Projectile {
public:
	FireBall(SDL_FRect _rect, float _speed, float _rotation, Vector2D _velocity) : Projectile(_rect, _speed, _rotation, _velocity, "assets/JsonAnimation/FireBall.json") {}
};

class Axe : public Weapon {
public:
	Axe() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Axe.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 3; m_range = 45.f; }
	const char* typeName() const override { return "Axe"; }
};
class Bow : public Weapon {
private:
	float m_count = 0;
public:
	Bow() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Bow.json") { m_rotationCenter = { 0, m_rect.h / 2 }; m_offSetX = 0, m_offSetY = -0.45f; m_angle = 180; m_isMelee = false; m_range = 0; }
	const char* typeName() const override { return "Bow"; }
	void update(float _dt) override;
};
class Club : public Weapon {
public:
	Club() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Club.json") { m_offSetX = -0.6f, m_offSetY = -0.8f;  m_damage = 2; m_range = 60.f; }
	const char* typeName() const override { return "Club"; }
};
class DoubleAxe : public Weapon {
public:
	DoubleAxe() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/DoubleAxe.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 5;  m_range = 50.f;}
	const char* typeName() const override { return "DoubleAxe"; }
};
class FatSword : public Weapon {
public:
	FatSword() : Weapon({ 0, 0, 32, 80 }, "assets/JsonAnimation/FatSword.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 3 ; m_range = 80.f; }
	const char* typeName() const override { return "FatSword"; }
};
class GoldenKnife : public Weapon {
public:
	GoldenKnife() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/GoldenKnife.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 2.f; m_range = 45.f; }
	const char* typeName() const override { return "GoldenKnife"; }
	void update(float _dt) override;

};
class GoldenSword : public Weapon {
public:
	GoldenSword() : Weapon({ 0, 0, 32, 70 }, "assets/JsonAnimation/GoldenSword.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 2.f; m_range = 70.f; }
	const char* typeName() const override { return "GoldenSword"; }
	void update(float _dt) override;
	
};
class GreenStaff : public Weapon {
public:
	GreenStaff() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/GreenStaff.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; }
	const char* typeName() const override { return "GreenStaff"; }
	void update(float _dt) override;
};
class Hammer : public Weapon {
public:
	Hammer() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Hammer.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 10.f; m_range = 50.f; m_cooldown = 3.f; }
	const char* typeName() const override { return "Hammer"; }
};
class Knife : public Weapon {
public:
	Knife() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Knife.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_cooldown = 0.01f; m_damage = 2.f; m_range = 20.f; }
	
	const char* typeName() const override { return "Knife"; }
};
class Mass : public Weapon {
public:
	Mass() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Mass.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 3.f; m_range = 50.f;; m_cooldown = 2.f; }
	const char* typeName() const override { return "Mass"; }
};
class NiceSword : public Weapon {
public:
	NiceSword() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/NiceSword.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 3.f; m_range = 65.f; }
	const char* typeName() const override { return "NiceSword"; }
};
class RedStaff : public Weapon {
public:
	RedStaff() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/RedStaff.json") { m_offSetX = 0, m_offSetY = -0.45f; m_angle = 180; m_isMelee = false; m_range = 0; }
	const char* typeName() const override { return "RedStaff"; }
	void update(float _dt) override;
};
class RustedSword : public Weapon {
public:
	RustedSword() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/RustedSword.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 2.f ;  m_range = 60.f; }
	const char* typeName() const override { return "RustedSword"; }
};
class SilverBigSword : public Weapon {
public:
	SilverBigSword() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/SilverBigSword.json") {m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 3.f, m_range = 75.f;}
	const char* typeName() const override { return "SilverBigSword"; }
};
class SilverButtonKnife : public Weapon {
public:
	SilverButtonKnife() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/SilverButterKnife.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; }
	const char* typeName() const override { return "SilverButtonKnife"; }
};
class SilverRapier : public Weapon {
public:
	SilverRapier() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/SilverRapier.json") {
		m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 5.f; m_range = 90; m_cooldown = 0.3f;
	}
	const char* typeName() const override { return "SilverRapier"; }
};
class SilverSword : public Weapon {
public:
	SilverSword() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/SilverSword.json") {
		m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 3.f ; m_range = 54;
	}
	const char* typeName() const override { return "SilverSword"; }
};
class Spear : public Weapon {
public:
	Spear() : Weapon({ 0, 0, 32, 128 }, "assets/JsonAnimation/Spear.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 4.f; m_range = 120.f; }
	const char* typeName() const override { return "Spear"; }
};
class Sword : public Weapon {
public:
	Sword() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Sword.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 3.f; m_range = 54; }
	const char* typeName() const override { return "Sword"; }
};
class Sword2 : public Weapon {
public:
	Sword2() : Weapon({ 0, 0, 32, 64 }, "assets/JsonAnimation/Sword2.json") { m_offSetX = -0.6f, m_offSetY = -0.8f; m_damage = 3.f; m_range = 54; }
	const char* typeName() const override { return "Sword2"; }
};
class LoveSword : public Weapon {
public:
	LoveSword() : Weapon({ 0, 0, 64, 128 }, "assets/JsonAnimation/LoveSword.json") { m_offSetX = -0.6f, m_offSetY = -0.85f;  m_damage = 6.f; m_range = 100.f; }
	const char* typeName() const override { return "LoveSword"; }
};