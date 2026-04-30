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
	GreenZombie() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/GreenZombie.json") { m_animator.ApplyScale({ 64,64 }); }
};
class DarkGuy : public BaseEnemy
{
public:
	DarkGuy() : BaseEnemy({ 0, 0, 32, 32 }, 100.f, 10, "assets/JsonAnimation/DarkGuy.json") { m_animator.ApplyScale({ 32,64 }); }
};
class Imp : public BaseEnemy
{
public:
	Imp() : BaseEnemy({ 0, 0, 32, 32 }, 200.f, 2, "assets/JsonAnimation/Imp.json") { m_animator.ApplyScale({ 30,30 }); }
};
class MaskedOrc : public BaseEnemy
{
public:
	MaskedOrc() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/MaskedOrc.json") { m_animator.ApplyScale({ 44,54 }); }
};
class NackedOrc : public BaseEnemy
{
public:
	NackedOrc() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/NackedOrc.json") { m_animator.ApplyScale({ 44,54 }); }
};
class PaintedOrc : public BaseEnemy
{
public:
	PaintedOrc() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/PaintedOrc.json") { m_animator.ApplyScale({ 44,54 }); }
};
class RedImp1 : public BaseEnemy
{
public:
	RedImp1() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/RedImp1.json") { m_animator.ApplyScale({ 40,58 }); }
};
class RedImp2 : public BaseEnemy
{
public:
	RedImp2() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/RedImp2.json") { m_animator.ApplyScale({ 40,58 }); }
};
class Skelet : public BaseEnemy
{
public:
	Skelet() : BaseEnemy({ 0, 0, 32, 32 }, 150.f, 5, "assets/JsonAnimation/Skelet.json") { m_animator.ApplyScale({ 50,60 }); }
};
