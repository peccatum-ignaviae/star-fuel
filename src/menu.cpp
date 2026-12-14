#include "menu.h"
#include "config.h"
#include "raylib.h"

const char *MAIN_MENU_ITEMS[MAIN_MENU_COUNT] = {"Play", "Settings", "Exit"};

void initSettings(Settings *settings)
{
    settings->musicVolume = MAX_VOLUME;
    settings->soundVolume = MAX_VOLUME;
    settings->fullscreen = false;
    settings->showFps = false;
}

void changeSetting(Settings *settings, int selected, int direction)
{
    switch (selected)
    {
    case SETTING_MUSIC:
        settings->musicVolume = settings->musicVolume + direction;
        if (settings->musicVolume < 0)
            settings->musicVolume = 0;
        if (settings->musicVolume > MAX_VOLUME)
            settings->musicVolume = MAX_VOLUME;
        break;
    case SETTING_SOUND:
        settings->soundVolume = settings->soundVolume + direction;
        if (settings->soundVolume < 0)
            settings->soundVolume = 0;
        if (settings->soundVolume > MAX_VOLUME)
            settings->soundVolume = MAX_VOLUME;
        break;
    case SETTING_FULLSCREEN:
        ToggleBorderlessWindowed();
        settings->fullscreen = IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
        break;
    case SETTING_SHOW_FPS:
        settings->showFps = !settings->showFps;
        break;
    }
}

void applyVolumes(Settings *settings, Music music, Sound shootSound, Sound explosionSound)
{
    float musicFactor = (float)settings->musicVolume / (float)MAX_VOLUME;
    float soundFactor = (float)settings->soundVolume / (float)MAX_VOLUME;
    SetMusicVolume(music, 0.5f * musicFactor);
    SetSoundVolume(shootSound, 0.15f * soundFactor);
    SetSoundVolume(explosionSound, 0.5f * soundFactor);
}

void drawCenteredText(const char *text, int y, int fontSize, Color color)
{
    int width = MeasureText(text, fontSize);
    DrawText(text, SCREEN_WIDTH / 2 - width / 2, y, fontSize, color);
}

static void drawMenuItem(const char *text, int index, int selected, int y)
{
    if (index == selected)
        drawCenteredText(TextFormat("> %s <", text), y, 30, YELLOW);
    else
        drawCenteredText(text, y, 30, RAYWHITE);
}

void drawMainMenu(int selected)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.5f));
    drawCenteredText("STAR FUEL", 90, 60, YELLOW);
    for (int i = 0; i < MAIN_MENU_COUNT; i++)
    {
        drawMenuItem(MAIN_MENU_ITEMS[i], i, selected, 220 + i * 50);
    }
    drawCenteredText("UP/DOWN - select   ENTER - confirm", SCREEN_HEIGHT - 50, 20, GRAY);
}

void drawSettings(Settings *settings, int selected)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.6f));
    drawCenteredText("SETTINGS", 60, 50, YELLOW);
    drawMenuItem(TextFormat("Music: %i", settings->musicVolume), SETTING_MUSIC, selected, 150);
    drawMenuItem(TextFormat("Sound: %i", settings->soundVolume), SETTING_SOUND, selected, 200);
    drawMenuItem(settings->fullscreen ? "Fullscreen: ON" : "Fullscreen: OFF", SETTING_FULLSCREEN, selected, 250);
    drawMenuItem(settings->showFps ? "Show FPS: ON" : "Show FPS: OFF", SETTING_SHOW_FPS, selected, 300);
    drawMenuItem("Back", SETTING_BACK, selected, 370);
    drawCenteredText("LEFT/RIGHT - change   ESC - back", SCREEN_HEIGHT - 50, 20, GRAY);
}

void drawPause()
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.5f));
    drawCenteredText("PAUSED", 200, 60, YELLOW);
    drawCenteredText("ESC - continue   ENTER - main menu", 290, 20, RAYWHITE);
}

void moveSelection(int *selected, int count)
{
    if (IsKeyPressed(KEY_DOWN))
        *selected = *selected + 1;
    if (IsKeyPressed(KEY_UP))
        *selected = *selected - 1;
    if (*selected >= count)
        *selected = 0;
    if (*selected < 0)
        *selected = count - 1;
}