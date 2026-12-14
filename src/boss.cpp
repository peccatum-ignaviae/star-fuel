#include "boss.h"
#include "config.h"
#include "raylib.h"

void spawnBoss(Boss *boss, int kind)
{
    boss->kind = kind;
    boss->x = (float)SCREEN_WIDTH / 2.0f;
    boss->y = -BOSS_RADII[kind];
    boss->speed = BOSS_SPEEDS[kind];
    boss->radius = BOSS_RADII[kind];
    boss->hp = BOSS_HP[kind];
    boss->fireTimer = 0.0f;
    boss->volley = 0;
    boss->active = true;
}

static void fireFan(Boss *boss, EnemyBullet *bullets, int bulletCount, float gunY, int count)
{
    float firstVx = -BOSS_BULLET_SIDE_SPEED * (float)(count / 2);
    for (int i = 0; i < count; i++)
    {
        float vx = firstVx + BOSS_BULLET_SIDE_SPEED * (float)i;
        fireEnemyBullet(bullets, bulletCount, boss->x, gunY, vx, ENEMY_BULLET_SPEED);
    }
}

static void fireAimed(Boss *boss, EnemyBullet *bullets, int bulletCount, float gunY,
                      float targetX, float targetY)
{
    float flightTime = (targetY - gunY) / ENEMY_BULLET_SPEED;
    if (flightTime < 0.1f)
        flightTime = 0.1f;
    float vx = (targetX - boss->x) / flightTime;

    fireEnemyBullet(bullets, bulletCount, boss->x, gunY, vx - BOSS_AIM_SPREAD, ENEMY_BULLET_SPEED);
    fireEnemyBullet(bullets, bulletCount, boss->x, gunY, vx, ENEMY_BULLET_SPEED);
    fireEnemyBullet(bullets, bulletCount, boss->x, gunY, vx + BOSS_AIM_SPREAD, ENEMY_BULLET_SPEED);
}

void updateBoss(Boss *boss, EnemyBullet *bullets, int bulletCount,
                float targetX, float targetY, float dt)
{
    if (!boss->active)
        return;

    if (boss->y < BOSS_TARGET_Y)
    {
        boss->y = boss->y + BOSS_ENTER_SPEED * dt;
        return;
    }

    boss->x = boss->x + boss->speed * dt;
    if (boss->x < boss->radius)
    {
        boss->x = boss->radius;
        boss->speed = -boss->speed;
    }
    if (boss->x > (float)SCREEN_WIDTH - boss->radius)
    {
        boss->x = (float)SCREEN_WIDTH - boss->radius;
        boss->speed = -boss->speed;
    }

    float interval = BOSS_FIRE_INTERVALS[boss->kind];
    if (boss->kind == BOSS_COUNT - 1 && boss->hp < BOSS_HP[boss->kind] / 2)
        interval = interval / 1.4f;

    boss->fireTimer = boss->fireTimer + dt;
    if (boss->fireTimer < interval)
        return;
    boss->fireTimer = 0.0f;
    boss->volley++;

    float gunY = boss->y + boss->radius * 0.6f;
    switch (boss->kind)
    {
    case 0:
        fireFan(boss, bullets, bulletCount, gunY, 3);
        break;
    case 1:
        fireAimed(boss, bullets, bulletCount, gunY, targetX, targetY);
        break;
    default:
        if (boss->volley % 2 == 0)
            fireAimed(boss, bullets, bulletCount, gunY, targetX, targetY);
        else
            fireFan(boss, bullets, bulletCount, gunY, 5);
        break;
    }
}

void drawBoss(Boss *boss, Texture2D *textures)
{
    if (!boss->active)
        return;

    Texture2D texture = textures[boss->kind];
    Rectangle source = {0.0f, 0.0f, (float)texture.width, (float)texture.height};
    float width = (float)texture.width * SPRITE_SCALE;
    float height = (float)texture.height * SPRITE_SCALE;
    Rectangle dest = {boss->x, boss->y, width, height};
    Vector2 origin = {width / 2.0f, height / 2.0f};
    DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
}

void drawBossHealthBar(Boss *boss)
{
    if (!boss->active)
        return;

    int barWidth = 400;
    int barHeight = 14;
    int x = SCREEN_WIDTH / 2 - barWidth / 2;
    int y = 20;
    int fill = barWidth * boss->hp / BOSS_HP[boss->kind];

    DrawRectangle(x, y, barWidth, barHeight, Fade(BLACK, 0.6f));
    DrawRectangle(x, y, fill, barHeight, RED);
    DrawRectangleLines(x, y, barWidth, barHeight, RAYWHITE);
    DrawText(TextFormat("BOSS %i/%i", boss->kind + 1, BOSS_COUNT), x + barWidth + 12, y - 2, 20, RED);
}
