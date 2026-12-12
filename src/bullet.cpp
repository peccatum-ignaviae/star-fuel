#include "bullet.h"
#include "config.h"
#include "raylib.h"

void fireBullet(Bullet *bullets, int count, Ship *ship)
{
    for (int i = 0; i < count; i++)
    {
        if (!bullets[i].active)
        {
            bullets[i].x = ship->x;
            bullets[i].y = ship->y - ship->halfSize;
            bullets[i].speed = 600.0f;
            bullets[i].active = true;
            return;
        }
    }
}

void updateBullets(Bullet *bullets, int count, float dt)
{
    for (int i = 0; i < count; i++)
    {
        if (bullets[i].active)
        {
            bullets[i].y = bullets[i].y - bullets[i].speed * dt;
            if (bullets[i].y < 0.0f)
            {
                bullets[i].active = false;
            }
        }
    }
}

void drawBullets(Bullet *bullets, int count, Texture2D texture)
{
    float frameSize = 16.0f;
    int frame = (int)(GetTime() * 10.0) % 2;
    Rectangle source = {(float)frame * frameSize, frameSize, frameSize, frameSize};
    float size = frameSize * SPRITE_SCALE;
    Vector2 origin = {size / 2.0f, size / 2.0f};

    for (int i = 0; i < count; i++)
    {
        if (bullets[i].active)
        {
            Rectangle dest = {bullets[i].x, bullets[i].y, size, size};
            DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
        }
    }
}

int countActiveBullets(Bullet *bullets, int count)
{
    int active = 0;
    for (int i = 0; i < count; i++)
    {
        if (bullets[i].active)
            active++;
    }
    return active;
}
