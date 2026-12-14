#pragma once

#include "ship.h"
#include "bullet.h"
#include "asteroid.h"
#include "explosion.h"
#include "enemy_bullet.h"
#include "boss.h"

const int STATE_PLAYING = 0;
const int STATE_GAME_OVER = 1;
const int STATE_MENU = 2;
const int STATE_SETTINGS = 3;
const int STATE_PAUSED = 4;

const int MAX_FUEL = 100;
const int SHOT_COST = 5;
const int FUEL_PER_KILL = 8;
const int ENEMY_HIT_FUEL = 20;

const int LEVEL_2_KILLS = 15;
const int LEVEL_3_KILLS = 30;

bool circlesOverlap(float x1, float y1, float r1, float x2, float y2, float r2);
int handleBulletHits(Bullet *bullets, int bulletCount, Asteroid *asteroids, int asteroidCount,
                     Explosion *explosions, int explosionCount);
bool shipHitAsteroid(Ship *ship, Asteroid *asteroids, int count);
void resetGame(Ship *ship, Bullet *bullets, Asteroid *asteroids,
               int *fuel, int *destroyedTotal, float *spawnTimer);
float currentSpawnInterval(int destroyedTotal);
int currentLevel(int destroyedTotal);
int handleEnemyBulletHits(Ship *ship, EnemyBullet *bullets, int count);
int handleBossHits(Bullet *bullets, int count, Boss *boss);
