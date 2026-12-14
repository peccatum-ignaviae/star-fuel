#pragma once

#include "raylib.h"
#include "enemy_bullet.h"

const int BOSS_TRIGGER_KILLS = 20;
const int BOSS_MAX_HP = 40;
const int BOSS_FUEL_REWARD = 50;
const int FUEL_PER_BOSS_HIT = 3;
const float BOSS_SPEED = 180.0f;
const float BOSS_ENTER_SPEED = 60.0f;
const float BOSS_TARGET_Y = 120.0f;
const float BOSS_RADIUS = 90.0f;
const float BOSS_FIRE_INTERVAL = 0.8f;
const float BOSS_BULLET_SIDE_SPEED = 120.0f;

struct Boss
{
    float x;
    float y;
    float speed;
    float radius;
    int hp;
    float fireTimer;
    bool active;
};

void spawnBoss(Boss *boss);
void updateBoss(Boss *boss, EnemyBullet *bullets, int bulletCount, float dt);
void drawBoss(Boss *boss, Texture2D texture);
void drawBossHealthBar(Boss *boss);
