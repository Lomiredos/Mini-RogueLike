#pragma once
#include "BaseEnemy.h"



//##TODO set custom size for all enemy
class BlackSlime : public BaseEnemy
{
public:
	BlackSlime() : BaseEnemy({ 0, 0, 16, 32 }, 150.f, 5, "assets/JsonAnimation/BlackSlime.json") { m_animator.ApplyScale({ 24,32 }); }
};
class GreenSlime : public BaseEnemy
{
public:
	GreenSlime() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/GreenSlime.json") { m_animator.ApplyScale({ 24,32 }); }
};

class BlueZombie : public BaseEnemy
{
public:
	BlueZombie() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/BlueZombie.json") { m_animator.ApplyScale({ 64,64 }); }
};
class GreenZombie : public BaseEnemy
{
public:
	GreenZombie() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/GreenZombie.json") {}
};
class DarkGuy : public BaseEnemy
{
public:
	DarkGuy() : BaseEnemy({ 0, 0, 32, 32 }, 100.f, 10, "assets/JsonAnimation/DarkGuy.json") {}
};
class Imp : public BaseEnemy
{
public:
	Imp() : BaseEnemy({ 0, 0, 32, 32 }, 200.f, 2, "assets/JsonAnimation/Imp.json") {}
};
class MaskedOrc : public BaseEnemy
{
public:
	MaskedOrc() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/MaskedOrc.json") {}
};
class NackedOrc : public BaseEnemy
{
public:
	NackedOrc() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/NackedOrc.json") {}
};
class PaintedOrc : public BaseEnemy
{
public:
	PaintedOrc() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/PaintedOrc.json") {}
};
class RedImp1 : public BaseEnemy
{
public:
	RedImp1() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/RedImp1.json") {}
};
class RedImp2 : public BaseEnemy
{
public:
	RedImp2() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/RedImp2.json") {}
};
class Skelet : public BaseEnemy
{
public:
	Skelet() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/Skelet.json") {}
};
