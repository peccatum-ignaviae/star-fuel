#include "ship.h"
#include "config.h"
#include "raylib.h"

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
