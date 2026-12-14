#include "ship.h"
#include "config.h"
#include "raylib.h"

void updateShip(Ship *ship, float dt)
{
    if (ship->invincibleTimer > 0.0f)
        ship->invincibleTimer = ship->invincibleTimer - dt;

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
    float minY = (float)SCREEN_HEIGHT * SHIP_TOP_LIMIT;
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

void drawShip(Ship *ship, Texture2D texture)
{
    if (ship->invincibleTimer > 0.0f && (int)(ship->invincibleTimer * 10.0f) % 2 == 0)
        return;

    float frameWidth = 16.0f;
    float frameHeight = 24.0f;
    int engineFrame = (int)(GetTime() * 10.0) % 2;

    Rectangle source = {2.0f * frameWidth, (float)engineFrame * frameHeight, frameWidth, frameHeight};
    float width = frameWidth * SPRITE_SCALE;
    float height = frameHeight * SPRITE_SCALE;
    Rectangle dest = {ship->x, ship->y, width, height};
    Vector2 origin = {width / 2.0f, height / 2.0f};

    DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
}

void drawLives(Ship *ship, Texture2D texture)
{
    float frameSize = 9.0f;
    float size = frameSize * SPRITE_SCALE;
    Rectangle full = {0.0f, 0.0f, frameSize, frameSize};
    Rectangle empty = {frameSize, 0.0f, frameSize, frameSize};
    Vector2 origin = {0.0f, 0.0f};

    for (int i = 0; i < MAX_LIVES; i++)
    {
        Rectangle dest = {20.0f + (float)i * (size + 6.0f), (float)SCREEN_HEIGHT - size - 20.0f, size, size};
        DrawTexturePro(texture, empty, dest, origin, 0.0f, WHITE);
        if (i < ship->lives)
            DrawTexturePro(texture, full, dest, origin, 0.0f, WHITE);
    }
}
