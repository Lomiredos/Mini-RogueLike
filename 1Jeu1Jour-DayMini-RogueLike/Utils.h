#pragma once
#include <SDL.h>
#include "Vector2D.h"

struct Camera {
    float x, y;

    Vector2D getPosition() { return { x, y }; }
};

//fait avec une IA
enum class Tile {
    EMPTY = 0,


    //Sol
    FLOOR_1 = 1, FLOOR_2, FLOOR_3, FLOOR_4,
    FLOOR_5, FLOOR_6, FLOOR_7, FLOOR_8,

    //Deco
    REDFLAG = 11, BLUEFLAG = 12,
    GREENFLAG = 13, YELLOWFLAG = 14,


    //sols avec des crane
    FLOOR_1B = 15, FLOOR_2B = 16, FLOOR_3B = 17,
    FLOOR_4B = 18, FLOOR_5B = 19, FLOOR_6B = 20,
    FLOOR_7B = 21, FLOOR_8B = 22,

    //##TODO corriger ca, ca marche pas
    // 
    //fontaine
    WALL_MID_FOUNTAIN_W = -35,
    WALL_BOTTOM_FOUNTAIN_W = -36,

    WALL_MID_FOUNTAIN_L = -37,
    WALL_BOTTOM_FOUNTAIN_L = -38,

    //top
    WALL_TOP_FOUNTAIN_1 = -39,
    WALL_TOP_FOUNTAIN_2 = -40,
    WALL_TOP_FOUNTAIN_3 = -41,


    // Mur du haut (la face visible du mur vue de dessus)
    WALL_TOP_LEFT  = -1,
    WALL_TOP_MID   = -2,
    WALL_TOP_RIGHT = -3,

    // Mur du milieu (la tranche du mur)
    WALL_MID_LEFT  = -4,
    WALL_MID       = -5,
    WALL_MID_RIGHT = -6,

    // Coins extérieurs (ex: angle sortant d'une salle)
    WALL_OUTER_TOP_LEFT    = -10,
    WALL_OUTER_TOP_RIGHT   = -11,
    WALL_OUTER_MID_LEFT    = -12,
    WALL_OUTER_MID_RIGHT   = -13,
    WALL_OUTER_FRONT_LEFT  = -14,
    WALL_OUTER_FRONT_RIGHT = -15,

    // Coins intérieurs (ex: angle rentrant quand deux couloirs se rejoignent)
    WALL_EDGE_TOP_LEFT      = -20,
    WALL_EDGE_TOP_RIGHT     = -21,
    WALL_EDGE_MID_LEFT      = -22,
    WALL_EDGE_MID_RIGHT     = -23,
    WALL_EDGE_MIDDOWN_LEFT  = -24,
    WALL_EDGE_MIDDOWN_RIGHT = -25,
    WALL_EDGE_BOTTOM_LEFT   = -26,
    WALL_EDGE_BOTTOM_RIGHT  = -27,

    // Jonctions en T (quand un mur arrive sur un autre perpendiculairement)
    WALL_TSHAPE_BOTTOM_RIGHT = -31,
    WALL_TSHAPE_BOTTOM_LEFT  = -32,
    WALL_TSHAPE_RIGHT        = -33,
    WALL_TSHAPE_LEFT         = -34,
};

inline bool isWalkable(Tile t) {
    return (int)t > 0;
}

inline bool isWall(Tile t) {
    return (int)t < 0;
}

struct Cell {
    Tile type = Tile::EMPTY;
};

void drawFilledCircle(SDL_Renderer* renderer, int cx, int cy, int r);
void drawCircle(SDL_Renderer* renderer, int cx, int cy, int r);

float lerp(float a, float b, float t);


