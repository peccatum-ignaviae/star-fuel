#pragma once

#include "raylib.h"

const int MAX_STARS = 100;
const float BACKGROUND_SPEED = 60.0f;
const float LEVEL_FADE_TIME = 2.5f;
const float CLOUD_SPEED = 150.0f;

struct Star
{
    float x;
    float y;
    float speed;
    float size;
};

void drawScrollingBackground(Texture2D texture, float scrollY, float alpha);
void drawCloudLayer(Texture2D texture, float scrollY);
void initStars(Star *stars, int count);
void updateStars(Star *stars, int count, float dt);
void drawStars(Star *stars, int count, float alpha);
void drawLevelBackground(int level, Texture2D river, Texture2D desert,
                         Star *stars, int starCount, float scrollY, float alpha);
