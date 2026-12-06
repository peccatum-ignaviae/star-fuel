#include "raylib.h"

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Star Fuel");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Star Fuel", 20, 20, 30, RAYWHITE);
        DrawFPS(SCREEN_WIDTH - 90, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
