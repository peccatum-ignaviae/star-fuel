#include "boss.h"
#include "config.h"
#include "raylib.h"

void spawnBoss(Boss *boss)
{
    boss->x = (float)SCREEN_WIDTH / 2.0f;
    boss->y = -BOSS_RADIUS;
    boss->speed = BOSS_SPEED;
    boss->radius = BOSS_RADIUS;
    boss->hp = BOSS_MAX_HP;
    boss->fireTimer = 0.0f;
    boss->active = true;
}

void updateBoss(Boss *boss, EnemyBullet *bullets, int bulletCount, float dt)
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

    boss->fireTimer = boss->fireTimer + dt;
    if (boss->fireTimer >= BOSS_FIRE_INTERVAL)
    {
        boss->fireTimer = 0.0f;
        float gunY = boss->y + boss->radius * 0.6f;
        fireEnemyBullet(bullets, bulletCount, boss->x, gunY, -BOSS_BULLET_SIDE_SPEED);
        fireEnemyBullet(bullets, bulletCount, boss->x, gunY, 0.0f);
        fireEnemyBullet(bullets, bulletCount, boss->x, gunY, BOSS_BULLET_SIDE_SPEED);
    }
}

void drawBoss(Boss *boss, Texture2D texture)
{
    if (!boss->active)
        return;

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
    int fill = barWidth * boss->hp / BOSS_MAX_HP;

    DrawRectangle(x, y, barWidth, barHeight, Fade(BLACK, 0.6f));
    DrawRectangle(x, y, fill, barHeight, RED);
    DrawRectangleLines(x, y, barWidth, barHeight, RAYWHITE);
    DrawText("BOSS", x - 60, y - 2, 20, RED);
}
