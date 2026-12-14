#pragma once

#include "raylib.h"

const int MAX_ASTEROIDS = 20;
const float SPAWN_INTERVAL = 1.0f;
const float SPAWN_INTERVAL_MIN = 0.3f;
const float SPAWN_SPEEDUP = 0.015f;

const int ENEMY_SMALL = 0;
const int ENEMY_MEDIUM = 1;
const int ENEMY_BIG = 2;

struct Asteroid
{
    float x;
    float y;
    float speed;
    float radius;
    int type;
    int hp;
    bool active;
};

void spawnAsteroid(Asteroid *asteroids, int count);
void updateAsteroids(Asteroid *asteroids, int count, float dt);
void drawAsteroids(Asteroid *asteroids, int count, Texture2D small, Texture2D medium, Texture2D big);
