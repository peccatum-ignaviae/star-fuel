#pragma once

const int MAX_ASTEROIDS = 20;
const float SPAWN_INTERVAL = 1.0f;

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
void drawAsteroids(Asteroid *asteroids, int count);
