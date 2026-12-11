#include "raylib.h"

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const float DT = 1.0f / 60.0f;

struct Ship
{
    float x;
    float y;
    float speed;
    float halfSize;
};

const int STATE_PLAYING = 0;
const int STATE_GAME_OVER = 1;

const int MAX_BULLETS = 32;
const int MAX_FUEL = 100;
const int SHOT_COST = 5;
const int FUEL_PER_KILL = 8;

struct Bullet
{
    float x;
    float y;
    float speed;
    bool active;
};

const int MAX_ASTEROIDS = 20;
const float SPAWN_INTERVAL = 1.0f;

struct Asteroid
{
    float x;
    float y;
    float speed;
    float radius;
    bool active;
};

void updateShip(Ship *ship, float dt)
{
    float dx = 0.0f;
    float dy = 0.0f;

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        dx = dx - 1.0f;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        dx = dx + 1.0f;
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        dy = dy - 1.0f;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        dy = dy + 1.0f;

    ship->x = ship->x + dx * ship->speed * dt;
    ship->y = ship->y + dy * ship->speed * dt;

    float minX = ship->halfSize;
    float maxX = (float)SCREEN_WIDTH - ship->halfSize;
    float minY = ship->halfSize;
    float maxY = (float)SCREEN_HEIGHT - ship->halfSize;

    if (ship->x < minX)
        ship->x = minX;
    if (ship->x > maxX)
        ship->x = maxX;
    if (ship->y < minY)
        ship->y = minY;
    if (ship->y > maxY)
        ship->y = maxY;
}

void drawShip(Ship *ship)
{
    Vector2 nose = {ship->x, ship->y - ship->halfSize};
    Vector2 left = {ship->x - ship->halfSize, ship->y + ship->halfSize};
    Vector2 right = {ship->x + ship->halfSize, ship->y + ship->halfSize};
    DrawTriangle(nose, left, right, SKYBLUE);
}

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

void spawnAsteroid(Asteroid *asteroids, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (!asteroids[i].active)
        {
            asteroids[i].radius = (float)GetRandomValue(15, 40);
            asteroids[i].x = (float)GetRandomValue((int)asteroids[i].radius, SCREEN_WIDTH - (int)asteroids[i].radius);
            asteroids[i].y = -asteroids[i].radius;
            asteroids[i].speed = (float)GetRandomValue(100, 250);
            asteroids[i].active = true;
            return;
        }
    }
}

void updateAsteroids(Asteroid *asteroids, int count, float dt)
{
    for (int i = 0; i < count; i++)
    {
        if (asteroids[i].active)
        {
            asteroids[i].y = asteroids[i].y + asteroids[i].speed * dt;
            if (asteroids[i].y - asteroids[i].radius > (float)SCREEN_HEIGHT)
            {
                asteroids[i].active = false;
            }
        }
    }
}

void drawAsteroids(Asteroid *asteroids, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (asteroids[i].active)
        {
            DrawCircle((int)asteroids[i].x, (int)asteroids[i].y, asteroids[i].radius, GRAY);
        }
    }
}

bool circlesOverlap(float x1, float y1, float r1, float x2, float y2, float r2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float r = r1 + r2;
    return dx * dx + dy * dy < r * r;
}

int handleBulletHits(Bullet *bullets, int bulletCount, Asteroid *asteroids, int asteroidCount)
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
                asteroids[a].active = false;
                destroyed++;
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

void resetGame(Ship *ship, Bullet *bullets, Asteroid *asteroids,
               int *fuel, int *destroyedTotal, float *spawnTimer)
{
    ship->x = (float)SCREEN_WIDTH / 2.0f;
    ship->y = (float)SCREEN_HEIGHT - 60.0f;
    ship->speed = 300.0f;
    ship->halfSize = 20.0f;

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

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Star Fuel");
    SetTargetFPS(60);

    Ship ship;
    Bullet bullets[MAX_BULLETS];
    Asteroid asteroids[MAX_ASTEROIDS];
    int fuel;
    int destroyedTotal;
    float spawnTimer;
    resetGame(&ship, bullets, asteroids, &fuel, &destroyedTotal, &spawnTimer);

    int state = STATE_PLAYING;

    while (!WindowShouldClose())
    {
        switch (state)
        {
        case STATE_PLAYING:
        {
            updateShip(&ship, DT);
            if (IsKeyPressed(KEY_SPACE) && fuel >= SHOT_COST)
            {
                fireBullet(bullets, MAX_BULLETS, &ship);
                fuel = fuel - SHOT_COST;
            }
            updateBullets(bullets, MAX_BULLETS, DT);

            spawnTimer = spawnTimer + DT;
            if (spawnTimer >= SPAWN_INTERVAL)
            {
                spawnTimer = 0.0f;
                spawnAsteroid(asteroids, MAX_ASTEROIDS);
            }
            updateAsteroids(asteroids, MAX_ASTEROIDS, DT);

            int destroyedNow = handleBulletHits(bullets, MAX_BULLETS, asteroids, MAX_ASTEROIDS);
            destroyedTotal = destroyedTotal + destroyedNow;
            fuel = fuel + destroyedNow * FUEL_PER_KILL;
            if (fuel > MAX_FUEL)
                fuel = MAX_FUEL;

            bool shipHit = shipHitAsteroid(&ship, asteroids, MAX_ASTEROIDS);
            bool outOfFuel = fuel < SHOT_COST && countActiveBullets(bullets, MAX_BULLETS) == 0;
            if (shipHit || outOfFuel)
            {
                state = STATE_GAME_OVER;
            }
            break;
        }
        case STATE_GAME_OVER:
            if (IsKeyPressed(KEY_ENTER))
            {
                resetGame(&ship, bullets, asteroids, &fuel, &destroyedTotal, &spawnTimer);
                state = STATE_PLAYING;
            }
            break;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        drawAsteroids(asteroids, MAX_ASTEROIDS);
        drawBullets(bullets, MAX_BULLETS);
        drawShip(&ship);
        DrawText("Star Fuel", 20, 20, 30, RAYWHITE);
        DrawText(TextFormat("Destroyed: %i", destroyedTotal), 20, 60, 20, RAYWHITE);
        DrawText(TextFormat("Fuel: %i", fuel), 20, 90, 20, YELLOW);
        if (state == STATE_GAME_OVER)
        {
            DrawText("GAME OVER", SCREEN_WIDTH / 2 - 150, SCREEN_HEIGHT / 2 - 40, 50, RED);
            DrawText("Press ENTER to restart", SCREEN_WIDTH / 2 - 130, SCREEN_HEIGHT / 2 + 20, 20, RAYWHITE);
        }
        DrawFPS(SCREEN_WIDTH - 90, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
