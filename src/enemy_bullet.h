#pragma once

#include "raylib.h"
#include "asteroid.h"

const int MAX_ENEMY_BULLETS = 32;
const float ENEMY_FIRE_INTERVAL = 0.9f;
const float ENEMY_BULLET_SPEED = 300.0f;
const float ENEMY_BULLET_EXTRA_SPEED = 150.0f;
const float ENEMY_BULLET_RADIUS = 6.0f;

struct EnemyBullet
{
    float x;
    float y;
    float speed;
    float vx;
    bool active;
};

void clearEnemyBullets(EnemyBullet *bullets, int count);
void fireEnemyBullet(EnemyBullet *bullets, int count, float x, float y, float vx, float speed);
void enemyFire(EnemyBullet *bullets, int bulletCount, Asteroid *asteroids, int asteroidCount);
void updateEnemyBullets(EnemyBullet *bullets, int count, float dt);
void drawEnemyBullets(EnemyBullet *bullets, int count, Texture2D texture);
