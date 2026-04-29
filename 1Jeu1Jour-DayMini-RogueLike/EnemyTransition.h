#pragma once
#include "Transition.h"
#include "Enemy.h"

class EnemieGoIdle: public Transition<Enemy> {};

class EnemieGoRun : public Transition<Enemy> {};