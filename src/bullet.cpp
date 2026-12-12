#include "bullet.h"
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

void drawBullets(Bullet *bullets, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (bullets[i].active)
        {
            DrawRectangle((int)bullets[i].x - 2, (int)bullets[i].y - 8, 4, 16, YELLOW);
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
