#pragma once

#include "raylib.h"

struct Ship
{
    float x;
    float y;
    float speed;
    float halfSize;
};

void updateShip(Ship *ship, float dt);
void drawShip(Ship *ship, Texture2D texture);
