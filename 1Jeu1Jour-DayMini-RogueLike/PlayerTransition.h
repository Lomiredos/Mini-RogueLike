#pragma once
#include "Transition.h"
#include "Player.h"

class PlayerGoIdle: public Transition<Player> {};

class PlayerGoRun : public Transition<Player> {};
