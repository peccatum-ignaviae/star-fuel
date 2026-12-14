#pragma once

#include "raylib.h"

const int MAIN_MENU_COUNT = 3;
const int MENU_PLAY = 0;
const int MENU_SETTINGS = 1;
const int MENU_EXIT = 2;

const int SETTINGS_COUNT = 5;
const int SETTING_MUSIC = 0;
const int SETTING_SOUND = 1;
const int SETTING_FULLSCREEN = 2;
const int SETTING_SHOW_FPS = 3;
const int SETTING_BACK = 4;

const int MAX_VOLUME = 10;

struct Settings
{
    int musicVolume;
    int soundVolume;
    bool fullscreen;
    bool showFps;
};

void initSettings(Settings *settings);
void moveSelection(int *selected, int count);
void changeSetting(Settings *settings, int selected, int direction);
void applyVolumes(Settings *settings, Music music, Sound shootSound, Sound explosionSound);
void drawCenteredText(const char *text, int y, int fontSize, Color color);
void drawMainMenu(int selected);
void drawSettings(Settings *settings, int selected);
void drawPause();
