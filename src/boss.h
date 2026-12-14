#pragma once

#include "raylib.h"
#include "enemy_bullet.h"

const int BOSS_COUNT = 3;
const int BOSS_KILLS[BOSS_COUNT] = {20, 40, 60};
const int BOSS_HP[BOSS_COUNT] = {30, 45, 60};
const float BOSS_SPEEDS[BOSS_COUNT] = {150.0f, 180.0f, 140.0f};
const float BOSS_RADII[BOSS_COUNT] = {90.0f, 90.0f, 105.0f};
const float BOSS_FIRE_INTERVALS[BOSS_COUNT] = {1.1f, 1.2f, 1.3f};

const int BOSS_FUEL_REWARD = 50;
const int FUEL_PER_BOSS_HIT = 5;
const float BOSS_ENTER_SPEED = 60.0f;
const float BOSS_TARGET_Y = 120.0f;
const float BOSS_BULLET_SIDE_SPEED = 120.0f;
const float BOSS_AIM_SPREAD = 60.0f;

struct Boss
{
    float x;
    float y;
    float speed;
    float radius;
    int kind;
    int hp;
    float fireTimer;
    bool active;
};

void spawnBoss(Boss *boss, int kind);
void updateBoss(Boss *boss, EnemyBullet *bullets, int bulletCount,
                float targetX, float targetY, float dt);
void drawBoss(Boss *boss, Texture2D *textures);
void drawBossHealthBar(Boss *boss);
