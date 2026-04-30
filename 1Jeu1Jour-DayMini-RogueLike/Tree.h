#pragma once
#include "Vector2D.h"
#include <vector>
#include <functional>

struct SkillNode {
    int id;
    const char* name;
    int cost;
    Vector2D worldPos;
    std::vector<int> requires;
    std::function<void()> callback;
};

#define SKILL_COUNT 27
extern SkillNode SKILLS[];
