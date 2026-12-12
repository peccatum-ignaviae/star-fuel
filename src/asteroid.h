#pragma once

#include "raylib.h"

const int MAX_ASTEROIDS = 20;
const float SPAWN_INTERVAL = 1.0f;
const float SPAWN_INTERVAL_MIN = 0.3f;
const float SPAWN_SPEEDUP = 0.02f;

struct Asteroid
{
    float x;
    float y;
    float speed;
    float radius;
    bool active;
};

void spawnAsteroid(Asteroid *asteroids, int count);
void updateAsteroids(Asteroid *asteroids, int count, float dt);
void drawAsteroids(Asteroid *asteroids, int count, Texture2D texture);
