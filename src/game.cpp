#include "game.h"
#include "config.h"

bool circlesOverlap(float x1, float y1, float r1, float x2, float y2, float r2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float r = r1 + r2;
    return dx * dx + dy * dy < r * r;
}

int handleBulletHits(Bullet *bullets, int bulletCount, Asteroid *asteroids, int asteroidCount,
                     Explosion *explosions, int explosionCount)
{
    int destroyed = 0;
    for (int b = 0; b < bulletCount; b++)
    {
        if (!bullets[b].active)
            continue;
        for (int a = 0; a < asteroidCount; a++)
        {
            if (!asteroids[a].active)
                continue;
            if (circlesOverlap(bullets[b].x, bullets[b].y, 4.0f,
                               asteroids[a].x, asteroids[a].y, asteroids[a].radius))
            {
                bullets[b].active = false;
                asteroids[a].hp--;
                if (asteroids[a].hp <= 0)
                {
                    asteroids[a].active = false;
                    spawnExplosion(explosions, explosionCount, asteroids[a].x, asteroids[a].y, asteroids[a].radius * 2.0f);
                    destroyed++;
                }
                break;
            }
        }
    }
    return destroyed;
}

bool shipHitAsteroid(Ship *ship, Asteroid *asteroids, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (asteroids[i].active &&
            circlesOverlap(ship->x, ship->y, ship->halfSize * 0.8f,
                           asteroids[i].x, asteroids[i].y, asteroids[i].radius))
        {
            return true;
        }
    }
    return false;
}

void resetGame(Ship *ship, Bullet *bullets, Asteroid *asteroids,
               int *fuel, int *destroyedTotal, float *spawnTimer)
{
    ship->x = (float)SCREEN_WIDTH / 2.0f;
    ship->y = (float)SCREEN_HEIGHT - 60.0f;
    ship->speed = 340.0f;
    ship->halfSize = 20.0f;
    ship->lives = MAX_LIVES;
    ship->invincibleTimer = 0.0f;

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        bullets[i].active = false;
    }
    for (int i = 0; i < MAX_ASTEROIDS; i++)
    {
        asteroids[i].active = false;
    }

    *fuel = MAX_FUEL;
    *destroyedTotal = 0;
    *spawnTimer = 0.0f;
}

float currentSpawnInterval(int destroyedTotal)
{
    float interval = SPAWN_INTERVAL - (float)destroyedTotal * SPAWN_SPEEDUP;
    if (interval < SPAWN_INTERVAL_MIN)
        interval = SPAWN_INTERVAL_MIN;
    return interval;
}

int currentLevel(int bossesDefeated)
{
    if (bossesDefeated >= 2)
        return 2;
    return bossesDefeated;
}

int handleEnemyBulletHits(Ship *ship, EnemyBullet *bullets, int count)
{
    int hits = 0;
    for (int i = 0; i < count; i++)
    {
        if (!bullets[i].active)
            continue;
        if (circlesOverlap(ship->x, ship->y, ship->halfSize * 0.8f,
                           bullets[i].x, bullets[i].y, ENEMY_BULLET_RADIUS))
        {
            bullets[i].active = false;
            hits++;
        }
    }
    return hits;
}

int handleBossHits(Bullet *bullets, int count, Boss *boss)
{
    if (!boss->active || boss->y < BOSS_TARGET_Y)
        return 0;

    int hits = 0;
    for (int i = 0; i < count; i++)
    {
        if (!bullets[i].active)
            continue;
        if (circlesOverlap(bullets[i].x, bullets[i].y, 4.0f,
                           boss->x, boss->y, boss->radius))
        {
            bullets[i].active = false;
            boss->hp--;
            hits++;
        }
    }
    return hits;
}