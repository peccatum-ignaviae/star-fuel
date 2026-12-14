#pragma once

#include "raylib.h"
#include "ship.h"

const int MAX_BULLETS = 32;
const float FIRE_COOLDOWN = 0.15f;

struct Bullet
{
    float x;
    float y;
    float speed;
    bool active;
};

void fireBullet(Bullet *bullets, int count, Ship *ship);
void updateBullets(Bullet *bullets, int count, float dt);
void drawBullets(Bullet *bullets, int count, Texture2D texture);
int countActiveBullets(Bullet *bullets, int count);
