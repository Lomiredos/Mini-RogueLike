#pragma once
#include <SDL.h>

struct Camera {
    float x, y;
    float vx, vy;
};

struct Cell {
    int type;
};

void drawFilledCircle(SDL_Renderer* renderer, int cx, int cy, int r);

float lerp(float a, float b, float t);

