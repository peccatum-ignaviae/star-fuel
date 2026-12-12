#include "explosion.h"

void clearExplosions(Explosion *explosions, int count)
{
    for (int i = 0; i < count; i++)
    {
        explosions[i].active = false;
    }
}

void updateExplosions(Explosion *explosions, int count, float dt)
{
    float duration = EXPLOSION_FRAME_TIME * (float)EXPLOSION_FRAMES;
    for (int i = 0; i < count; i++)
    {
        if (explosions[i].active)
        {
            explosions[i].timer = explosions[i].timer + dt;
            if (explosions[i].timer >= duration)
            {
                explosions[i].active = false;
            }
        }
    }
}

void drawExplosions(Explosion *explosions, int count, Texture2D texture)
{
    float frameSize = 16.0f;
    for (int i = 0; i < count; i++)
    {
        if (explosions[i].active)
        {
            int frame = (int)(explosions[i].timer / EXPLOSION_FRAME_TIME);
            if (frame >= EXPLOSION_FRAMES)
                frame = EXPLOSION_FRAMES - 1;

            Rectangle source = {(float)frame * frameSize, 0.0f, frameSize, frameSize};
            Rectangle dest = {explosions[i].x, explosions[i].y, explosions[i].size, explosions[i].size};
            Vector2 origin = {explosions[i].size / 2.0f, explosions[i].size / 2.0f};
            DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
        }
    }
}

void spawnExplosion(Explosion *explosions, int count, float x, float y, float size)
{
    for (int i = 0; i < count; i++)
    {
        if (!explosions[i].active)
        {
            explosions[i].x = x;
            explosions[i].y = y;
            explosions[i].size = size;
            explosions[i].timer = 0;
            explosions[i].active = true;
            return;
        }
    }
}
