#include "asteroid.h"
#include "config.h"
#include "raylib.h"

void spawnAsteroid(Asteroid *asteroids, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (!asteroids[i].active)
        {
            int roll = GetRandomValue(1, 100);
            if (roll <= 50)
                asteroids[i].type = ENEMY_SMALL;
            else if (roll <= 80)
                asteroids[i].type = ENEMY_MEDIUM;
            else
                asteroids[i].type = ENEMY_BIG;

            switch (asteroids[i].type)
            {
            case ENEMY_SMALL:
                asteroids[i].radius = 20.0f;
                asteroids[i].speed = (float)GetRandomValue(220, 300);
                asteroids[i].hp = 1;
                break;
            case ENEMY_MEDIUM:
                asteroids[i].radius = 32.0f;
                asteroids[i].speed = (float)GetRandomValue(150, 220);
                asteroids[i].hp = 2;
                break;
            default:
                asteroids[i].radius = 42.0f;
                asteroids[i].speed = (float)GetRandomValue(80, 130);
                asteroids[i].hp = 3;
                break;
            }

            asteroids[i].x = (float)GetRandomValue((int)asteroids[i].radius, SCREEN_WIDTH - (int)asteroids[i].radius);
            asteroids[i].y = -asteroids[i].radius;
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

void drawAsteroids(Asteroid *asteroids, int count, Texture2D small, Texture2D medium, Texture2D big)
{
    int frame = (int)(GetTime() * 10.0) % 2;

    for (int i = 0; i < count; i++)
    {
        if (!asteroids[i].active)
            continue;

        Texture2D texture = big;
        float frameWidth = 32.0f;
        float frameHeight = 32.0f;
        switch (asteroids[i].type)
        {
        case ENEMY_SMALL:
            texture = small;
            frameWidth = 16.0f;
            frameHeight = 16.0f;
            break;
        case ENEMY_MEDIUM:
            texture = medium;
            frameWidth = 32.0f;
            frameHeight = 16.0f;
            break;
        }

        Rectangle source = {(float)frame * frameWidth, 0.0f, frameWidth, frameHeight};
        float width = frameWidth * SPRITE_SCALE;
        float height = frameHeight * SPRITE_SCALE;
        Rectangle dest = {asteroids[i].x, asteroids[i].y, width, height};
        Vector2 origin = {width / 2.0f, height / 2.0f};
        DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
    }
}
