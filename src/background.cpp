#include "background.h"
#include "config.h"

void drawScrollingBackground(Texture2D texture, float scrollY, float alpha)
{
    float scale = (float)SCREEN_WIDTH / (float)texture.width;
    float height = (float)texture.height * scale;

    float offset = scrollY;
    while (offset >= height)
        offset = offset - height;

    Rectangle source = {0.0f, 0.0f, (float)texture.width, (float)texture.height};
    Rectangle top = {0.0f, offset - height, (float)SCREEN_WIDTH, height};
    Rectangle bottom = {0.0f, offset, (float)SCREEN_WIDTH, height};
    Vector2 origin = {0.0f, 0.0f};

    DrawTexturePro(texture, source, top, origin, 0.0f, Fade(WHITE, alpha));
    DrawTexturePro(texture, source, bottom, origin, 0.0f, Fade(WHITE, alpha));
}

void drawCloudLayer(Texture2D texture, float scrollY)
{
    float scale = (float)SCREEN_WIDTH / (float)texture.width;
    float height = (float)texture.height * scale;
    float period = (float)SCREEN_HEIGHT + height * 2.0f;

    float offset = scrollY;
    while (offset >= period)
        offset = offset - period;

    Rectangle source = {0.0f, 0.0f, (float)texture.width, (float)texture.height};
    Rectangle dest = {0.0f, offset - height, (float)SCREEN_WIDTH, height};
    Vector2 origin = {0.0f, 0.0f};

    DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
}

void initStars(Star *stars, int count)
{
    for (int i = 0; i < count; i++)
    {
        stars[i].x = (float)GetRandomValue(0, SCREEN_WIDTH);
        stars[i].y = (float)GetRandomValue(0, SCREEN_HEIGHT);
        stars[i].size = (float)GetRandomValue(1, 3);
        stars[i].speed = stars[i].size * 40.0f;
    }
}

void updateStars(Star *stars, int count, float dt)
{
    for (int i = 0; i < count; i++)
    {
        stars[i].y = stars[i].y + stars[i].speed * dt;
        if (stars[i].y > (float)SCREEN_HEIGHT)
        {
            stars[i].y = 0.0f;
            stars[i].x = (float)GetRandomValue(0, SCREEN_WIDTH);
        }
    }
}

void drawStars(Star *stars, int count, float alpha)
{
    for (int i = 0; i < count; i++)
    {
        DrawRectangle((int)stars[i].x, (int)stars[i].y, (int)stars[i].size, (int)stars[i].size, Fade(RAYWHITE, alpha));
    }
}

void drawLevelBackground(int level, Texture2D river, Texture2D desert,
                         Star *stars, int starCount, float scrollY, float alpha)
{
    switch (level)
    {
    case 0:
        drawScrollingBackground(river, scrollY, alpha);
        break;
    case 1:
        drawScrollingBackground(desert, scrollY, alpha);
        break;
    default:
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, alpha));
        drawStars(stars, starCount, alpha);
        break;
    }
}
