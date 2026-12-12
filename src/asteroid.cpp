#include "asteroid.h"
#include "config.h"
#include "raylib.h"

void spawnAsteroid(Asteroid *asteroids, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (!asteroids[i].active)
        {
            asteroids[i].radius = (float)GetRandomValue(15, 40);
            asteroids[i].x = (float)GetRandomValue((int)asteroids[i].radius, SCREEN_WIDTH - (int)asteroids[i].radius);
            asteroids[i].y = -asteroids[i].radius;
            asteroids[i].speed = (float)GetRandomValue(100, 250);
            asteroids[i].active = true;
            return;
        }
    }
}

void updateAsteroids(Asteroid *asteroids, int count, float dt)
{
    for (int i = 0; i < count; i++)
    {
        if (asteroids[i].active)
        {
            asteroids[i].y = asteroids[i].y + asteroids[i].speed * dt;
            if (asteroids[i].y - asteroids[i].radius > (float)SCREEN_HEIGHT)
            {
                asteroids[i].active = false;
            }
        }
    }
}

void drawAsteroids(Asteroid *asteroids, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (asteroids[i].active)
        {
            DrawCircle((int)asteroids[i].x, (int)asteroids[i].y, asteroids[i].radius, GRAY);
        }
    }
}
