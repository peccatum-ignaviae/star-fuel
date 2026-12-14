#include "enemy_bullet.h"
#include "config.h"
#include "raylib.h"

void clearEnemyBullets(EnemyBullet *bullets, int count)
{
    for (int i = 0; i < count; i++)
    {
        bullets[i].active = false;
    }
}

void fireEnemyBullet(EnemyBullet *bullets, int count, float x, float y, float vx, float speed)
{
    for (int i = 0; i < count; i++)
    {
        if (!bullets[i].active)
        {
            bullets[i].x = x;
            bullets[i].y = y;
            bullets[i].speed = speed;
            bullets[i].vx = vx;
            bullets[i].active = true;
            return;
        }
    }
}

void enemyFire(EnemyBullet *bullets, int bulletCount, Asteroid *asteroids, int asteroidCount)
{
    int ready = 0;
    for (int i = 0; i < asteroidCount; i++)
    {
        if (asteroids[i].active && asteroids[i].y > 0.0f)
            ready++;
    }
    if (ready == 0)
        return;

    int pick = GetRandomValue(0, ready - 1);
    int shooter = -1;
    for (int i = 0; i < asteroidCount; i++)
    {
        if (asteroids[i].active && asteroids[i].y > 0.0f)
        {
            if (pick == 0)
            {
                shooter = i;
                break;
            }
            pick--;
        }
    }

    fireEnemyBullet(bullets, bulletCount, asteroids[shooter].x,
                    asteroids[shooter].y + asteroids[shooter].radius, 0.0f,
                    asteroids[shooter].speed + ENEMY_BULLET_EXTRA_SPEED);
}

void updateEnemyBullets(EnemyBullet *bullets, int count, float dt)
{
    for (int i = 0; i < count; i++)
    {
        if (bullets[i].active)
        {
            bullets[i].x = bullets[i].x + bullets[i].vx * dt;
            bullets[i].y = bullets[i].y + bullets[i].speed * dt;
            if (bullets[i].y > (float)SCREEN_HEIGHT)
            {
                bullets[i].active = false;
            }
        }
    }
}

void drawEnemyBullets(EnemyBullet *bullets, int count, Texture2D texture)
{
    float frameSize = 16.0f;
    int frame = (int)(GetTime() * 10.0) % 2;
    Rectangle source = {(float)frame * frameSize, 0.0f, frameSize, frameSize};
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
