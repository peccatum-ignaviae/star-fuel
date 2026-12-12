#pragma once

#include "raylib.h"

const int MAX_EXPLOSIONS = 20;
const int EXPLOSION_FRAMES = 5;
const float EXPLOSION_FRAME_TIME = 0.08f;

struct Explosion
{
    float x;
    float y;
    float size;
    float timer;
    bool active;
};

void clearExplosions(Explosion *explosions, int count);
void spawnExplosion(Explosion *explosions, int count, float x, float y, float size);
void updateExplosions(Explosion *explosions, int count, float dt);
void drawExplosions(Explosion *explosions, int count, Texture2D texture);
