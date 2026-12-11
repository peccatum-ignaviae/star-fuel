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

const int MAX_BULLETS = 32;

struct Bullet
{
    float x;
    float y;
    float speed;
    bool active;
};

void updateShip(Ship* ship, float dt)
{
    float dx = 0.0f;
    float dy = 0.0f;

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  dx = dx - 1.0f;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) dx = dx + 1.0f;
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))    dy = dy - 1.0f;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))  dy = dy + 1.0f;

    ship->x = ship->x + dx * ship->speed * dt;
    ship->y = ship->y + dy * ship->speed * dt;

    float minX = ship->halfSize;
    float maxX = (float)SCREEN_WIDTH - ship->halfSize;
    float minY = ship->halfSize;
    float maxY = (float)SCREEN_HEIGHT - ship->halfSize;

    if (ship->x < minX) ship->x = minX;
    if (ship->x > maxX) ship->x = maxX;
    if (ship->y < minY) ship->y = minY;
    if (ship->y > maxY) ship->y = maxY;
}

void drawShip(Ship* ship)
{
    Vector2 nose  = { ship->x, ship->y - ship->halfSize };
    Vector2 left  = { ship->x - ship->halfSize, ship->y + ship->halfSize };
    Vector2 right = { ship->x + ship->halfSize, ship->y + ship->halfSize };
    DrawTriangle(nose, left, right, SKYBLUE);
}

void fireBullet(Bullet* bullets, int count, Ship* ship)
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

void updateBullets(Bullet* bullets, int count, float dt)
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

void drawBullets(Bullet* bullets, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (bullets[i].active)
        {
            DrawRectangle((int)bullets[i].x - 2, (int)bullets[i].y - 8, 4, 16, YELLOW);
        }
    }
}

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Star Fuel");
    SetTargetFPS(60);

    Ship ship;
    ship.x = (float)SCREEN_WIDTH / 2.0f;
    ship.y = (float)SCREEN_HEIGHT - 60.0f;
    ship.speed = 300.0f;
    ship.halfSize = 20.0f;

    Bullet bullets[MAX_BULLETS];
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        bullets[i].active = false;
    }

    while (!WindowShouldClose())
    {
        updateShip(&ship, DT);
        if (IsKeyPressed(KEY_SPACE))
        {
            fireBullet(bullets, MAX_BULLETS, &ship);
        }
        updateBullets(bullets, MAX_BULLETS, DT);

        BeginDrawing();
        ClearBackground(BLACK);
        drawBullets(bullets, MAX_BULLETS);
        drawShip(&ship);
        DrawText("Star Fuel", 20, 20, 30, RAYWHITE);
        DrawFPS(SCREEN_WIDTH - 90, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
