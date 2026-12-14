#pragma once

#include "raylib.h"

const int MAX_LIVES = 3;
const float INVINCIBLE_TIME = 2.0f;
const float SHIP_TOP_LIMIT = 0.4f;

struct Ship
{
    float x;
    float y;
    float speed;
    float halfSize;
    int lives;
    float invincibleTimer;
};

void updateShip(Ship *ship, float dt);
void drawShip(Ship *ship, Texture2D texture);
void drawLives(Ship *ship, Texture2D texture);
