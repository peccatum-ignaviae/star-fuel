#include "raylib.h"
#include "config.h"
#include "ship.h"
#include "bullet.h"
#include "asteroid.h"
#include "game.h"
#include "background.h"
#include "explosion.h"
#include "enemy_bullet.h"
#include "menu.h"
#include "boss.h"
#include "save.h"

int main()
{
    ChangeDirectory(GetApplicationDirectory());
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Star Fuel");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    HideCursor();
    InitAudioDevice();

    Music music = LoadMusicStream("assets/music.ogg");
    PlayMusicStream(music);

    Sound shootSound = LoadSound("assets/shoot.ogg");
    Sound explosionSound = LoadSound("assets/explosion.ogg");
    SetMasterVolume(0.5f);

    Settings settings;
    initSettings(&settings);
    applyVolumes(&settings, music, shootSound, explosionSound);
    ToggleBorderlessWindowed();
    settings.fullscreen = true;

    Texture2D shipTexture = LoadTexture("assets/ship.png");
    Texture2D bulletTexture = LoadTexture("assets/laser-bolts.png");
    Texture2D enemySmallTexture = LoadTexture("assets/enemy-small.png");
    Texture2D enemyMediumTexture = LoadTexture("assets/enemy-medium.png");
    Texture2D enemyTexture = LoadTexture("assets/enemy-big.png");
    Texture2D riverTexture = LoadTexture("assets/river-background.png");
    Texture2D desertTexture = LoadTexture("assets/desert-background.png");
    Texture2D cloudsTexture = LoadTexture("assets/clouds.png");
    Texture2D explosionTexture = LoadTexture("assets/explosion.png");
    Texture2D bossTextures[BOSS_COUNT];
    bossTextures[0] = LoadTexture("assets/boss.png");
    bossTextures[1] = LoadTexture("assets/boss2.png");
    bossTextures[2] = LoadTexture("assets/boss3.png");
    Texture2D heartsTexture = LoadTexture("assets/hearts.png");

    RenderTexture2D screen = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);

    Explosion explosions[MAX_EXPLOSIONS];
    clearExplosions(explosions, MAX_EXPLOSIONS);

    Star stars[MAX_STARS];
    initStars(stars, MAX_STARS);
    float backgroundScroll = 0.0f;
    float cloudScroll = 0.0f;
    int previousLevel = 0;
    int oldLevel = 0;
    float fadeTimer = 0.0f;

    Ship ship;
    Bullet bullets[MAX_BULLETS];
    Asteroid asteroids[MAX_ASTEROIDS];
    EnemyBullet enemyBullets[MAX_ENEMY_BULLETS];
    float enemyFireTimer = 0.0f;
    float fireCooldown = 0.0f;
    Boss boss;
    boss.active = false;
    int bossIndex = 0;
    int fuel;
    int destroyedTotal;
    float spawnTimer;
    resetGame(&ship, bullets, asteroids, &fuel, &destroyedTotal, &spawnTimer);
    clearEnemyBullets(enemyBullets, MAX_ENEMY_BULLETS);

    int state = STATE_MENU;
    int best = loadBestScore();
    int menuSelected = 0;
    int settingsSelected = 0;
    bool quit = false;

    while (!WindowShouldClose() && !quit)
    {
        UpdateMusicStream(music);
        backgroundScroll = backgroundScroll + BACKGROUND_SPEED * DT;
        cloudScroll = cloudScroll + CLOUD_SPEED * DT;
        updateStars(stars, MAX_STARS, DT);
        updateExplosions(explosions, MAX_EXPLOSIONS, DT);

        int level = currentLevel(bossIndex);
        if (level != previousLevel)
        {
            oldLevel = previousLevel;
            previousLevel = level;
            fadeTimer = LEVEL_FADE_TIME;
        }
        if (fadeTimer > 0.0f)
            fadeTimer = fadeTimer - DT;

        switch (state)
        {
        case STATE_MENU:
            moveSelection(&menuSelected, MAIN_MENU_COUNT);
            if (IsKeyPressed(KEY_ENTER))
            {
                switch (menuSelected)
                {
                case MENU_PLAY:
                    resetGame(&ship, bullets, asteroids, &fuel, &destroyedTotal, &spawnTimer);
                    clearEnemyBullets(enemyBullets, MAX_ENEMY_BULLETS);
                    enemyFireTimer = 0.0f;
                    boss.active = false;
                    bossIndex = 0;
                    state = STATE_PLAYING;
                    break;
                case MENU_SETTINGS:
                    settingsSelected = 0;
                    state = STATE_SETTINGS;
                    break;
                case MENU_EXIT:
                    quit = true;
                    break;
                }
            }
            break;
        case STATE_SETTINGS:
            moveSelection(&settingsSelected, SETTINGS_COUNT);
            if (IsKeyPressed(KEY_RIGHT))
                changeSetting(&settings, settingsSelected, 1);
            if (IsKeyPressed(KEY_LEFT))
                changeSetting(&settings, settingsSelected, -1);
            if (IsKeyPressed(KEY_ENTER))
            {
                if (settingsSelected == SETTING_BACK)
                    state = STATE_MENU;
                else
                    changeSetting(&settings, settingsSelected, 1);
            }
            if (IsKeyPressed(KEY_ESCAPE))
                state = STATE_MENU;
            applyVolumes(&settings, music, shootSound, explosionSound);
            break;
        case STATE_PAUSED:
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P))
                state = STATE_PLAYING;
            if (IsKeyPressed(KEY_ENTER))
            {
                if (destroyedTotal > best)
                {
                    best = destroyedTotal;
                    saveBestScore(best);
                }
                state = STATE_MENU;
            }
            break;
        case STATE_PLAYING:
        {
            if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P))
            {
                state = STATE_PAUSED;
                break;
            }
            updateShip(&ship, DT);
            fireCooldown = fireCooldown - DT;
            if (IsKeyDown(KEY_SPACE) && fireCooldown <= 0.0f && fuel >= SHOT_COST)
            {
                fireCooldown = FIRE_COOLDOWN;
                fireBullet(bullets, MAX_BULLETS, &ship);
                PlaySound(shootSound);
                fuel = fuel - SHOT_COST;
            }
            updateBullets(bullets, MAX_BULLETS, DT);

            if (!boss.active && bossIndex < BOSS_COUNT && destroyedTotal >= BOSS_KILLS[bossIndex])
                spawnBoss(&boss, bossIndex);

            spawnTimer = spawnTimer + DT;
            if (!boss.active && spawnTimer >= currentSpawnInterval(destroyedTotal))
            {
                spawnTimer = 0.0f;
                spawnAsteroid(asteroids, MAX_ASTEROIDS);
            }
            updateAsteroids(asteroids, MAX_ASTEROIDS, DT);
            updateBoss(&boss, enemyBullets, MAX_ENEMY_BULLETS, ship.x, ship.y, DT);

            enemyFireTimer = enemyFireTimer + DT;
            if (enemyFireTimer >= ENEMY_FIRE_INTERVAL)
            {
                enemyFireTimer = 0.0f;
                enemyFire(enemyBullets, MAX_ENEMY_BULLETS, asteroids, MAX_ASTEROIDS);
            }
            updateEnemyBullets(enemyBullets, MAX_ENEMY_BULLETS, DT);

            int destroyedNow = handleBulletHits(bullets, MAX_BULLETS, asteroids, MAX_ASTEROIDS,
                                                explosions, MAX_EXPLOSIONS);
            destroyedTotal = destroyedTotal + destroyedNow;
            if (destroyedNow > 0)
                PlaySound(explosionSound);
            fuel = fuel + destroyedNow * FUEL_PER_KILL;

            int bossHits = handleBossHits(bullets, MAX_BULLETS, &boss);
            fuel = fuel + bossHits * FUEL_PER_BOSS_HIT;
            if (boss.active && boss.hp <= 0)
            {
                boss.active = false;
                spawnExplosion(explosions, MAX_EXPLOSIONS, boss.x, boss.y, boss.radius * 2.5f);
                PlaySound(explosionSound);
                fuel = MAX_FUEL;
                ship.lives = MAX_LIVES;
                bossIndex++;
                if (bossIndex == BOSS_COUNT)
                {
                    clearEnemyBullets(enemyBullets, MAX_ENEMY_BULLETS);
                    if (destroyedTotal > best)
                    {
                        best = destroyedTotal;
                        saveBestScore(best);
                    }
                    state = STATE_VICTORY;
                    break;
                }
            }
            if (fuel > MAX_FUEL)
                fuel = MAX_FUEL;

            int enemyHits = handleEnemyBulletHits(&ship, enemyBullets, MAX_ENEMY_BULLETS);

            bool shipHit = shipHitAsteroid(&ship, asteroids, MAX_ASTEROIDS);
            if (enemyHits > 0)
                shipHit = true;
            if (boss.active && circlesOverlap(ship.x, ship.y, ship.halfSize * 0.8f, boss.x, boss.y, boss.radius * 0.7f))
                shipHit = true;
            bool outOfFuel = fuel < SHOT_COST && countActiveBullets(bullets, MAX_BULLETS) == 0;
            if (shipHit && ship.invincibleTimer <= 0.0f)
            {
                ship.lives = ship.lives - 1;
                ship.invincibleTimer = INVINCIBLE_TIME;
                spawnExplosion(explosions, MAX_EXPLOSIONS, ship.x, ship.y, 60.0f);
                PlaySound(explosionSound);
            }
            if (ship.lives <= 0 || outOfFuel)
            {
                state = STATE_GAME_OVER;
                if (destroyedTotal > best)
                {
                    best = destroyedTotal;
                    saveBestScore(best);
                }
            }
            break;
        }
        case STATE_GAME_OVER:
            if (IsKeyPressed(KEY_ENTER))
            {
                resetGame(&ship, bullets, asteroids, &fuel, &destroyedTotal, &spawnTimer);
                clearEnemyBullets(enemyBullets, MAX_ENEMY_BULLETS);
                enemyFireTimer = 0.0f;
                boss.active = false;
                bossIndex = 0;
                state = STATE_PLAYING;
            }
            if (IsKeyPressed(KEY_ESCAPE))
                state = STATE_MENU;
            break;
        case STATE_VICTORY:
            if (IsKeyPressed(KEY_ENTER))
            {
                resetGame(&ship, bullets, asteroids, &fuel, &destroyedTotal, &spawnTimer);
                clearEnemyBullets(enemyBullets, MAX_ENEMY_BULLETS);
                enemyFireTimer = 0.0f;
                boss.active = false;
                bossIndex = 0;
                state = STATE_PLAYING;
            }
            if (IsKeyPressed(KEY_ESCAPE))
                state = STATE_MENU;
            break;
        }

        BeginTextureMode(screen);
        ClearBackground(BLACK);
        float newAlpha = 1.0f;
        if (fadeTimer > 0.0f)
        {
            drawLevelBackground(oldLevel, riverTexture, desertTexture, stars, MAX_STARS, backgroundScroll, 1.0f);
            newAlpha = 1.0f - fadeTimer / LEVEL_FADE_TIME;
        }
        drawLevelBackground(level, riverTexture, desertTexture, stars, MAX_STARS, backgroundScroll, newAlpha);
        if (level < 2)
            drawCloudLayer(cloudsTexture, cloudScroll);

        switch (state)
        {
        case STATE_MENU:
            drawMainMenu(menuSelected);
            break;
        case STATE_SETTINGS:
            drawSettings(&settings, settingsSelected);
            break;
        default:
            drawAsteroids(asteroids, MAX_ASTEROIDS, enemySmallTexture, enemyMediumTexture, enemyTexture);
            drawBoss(&boss, bossTextures);
            drawBullets(bullets, MAX_BULLETS, bulletTexture);
            drawEnemyBullets(enemyBullets, MAX_ENEMY_BULLETS, bulletTexture);
            drawShip(&ship, shipTexture);
            drawExplosions(explosions, MAX_EXPLOSIONS, explosionTexture);
            DrawText("Star Fuel", 20, 20, 30, RAYWHITE);
            DrawText(TextFormat("Destroyed: %i", destroyedTotal), 20, 60, 20, RAYWHITE);
            int barWidth = 16;
            int barHeight = 200;
            int barX = SCREEN_WIDTH - barWidth - 20;
            int barY = SCREEN_HEIGHT / 2 - barHeight / 2;
            int fill = barHeight * fuel / MAX_FUEL;

            Color barColor = GREEN;
            if (fuel < 50)
                barColor = YELLOW;
            if (fuel < 20)
                barColor = RED;

            DrawRectangle(barX, barY, barWidth, barHeight, Fade(BLACK, 0.6f));
            DrawRectangle(barX, barY + barHeight - fill, barWidth, fill, barColor);
            DrawRectangleLines(barX, barY, barWidth, barHeight, RAYWHITE);
            int labelWidth = MeasureText("FUEL", 20);
            DrawText("FUEL", barX + barWidth / 2 - labelWidth / 2, barY - 28, 20, barColor);
            DrawText(TextFormat("%i", fuel), barX - 10, barY + barHeight + 8, 20, RAYWHITE);
            int shownBest = best;
            if (destroyedTotal > shownBest)
                shownBest = destroyedTotal;
            DrawText(TextFormat("Best: %i", shownBest), 20, 90, 20, BLUE);
            drawLives(&ship, heartsTexture);
            drawBossHealthBar(&boss);
            if (state == STATE_PAUSED)
                drawPause();
            if (state == STATE_GAME_OVER)
            {
                drawCenteredText("GAME OVER", SCREEN_HEIGHT / 2 - 40, 50, RED);
                drawCenteredText("ENTER - restart   ESC - main menu", SCREEN_HEIGHT / 2 + 20, 20, RAYWHITE);
            }
            if (state == STATE_VICTORY)
            {
                drawCenteredText("VICTORY!", SCREEN_HEIGHT / 2 - 70, 60, GOLD);
                drawCenteredText(TextFormat("Score: %i", destroyedTotal), SCREEN_HEIGHT / 2, 30, RAYWHITE);
                drawCenteredText("ENTER - play again   ESC - main menu", SCREEN_HEIGHT / 2 + 50, 20, RAYWHITE);
            }
            break;
        }
        if (settings.showFps)
            DrawFPS(SCREEN_WIDTH - 90, 10);
        EndTextureMode();

        float scaleX = (float)GetScreenWidth() / (float)SCREEN_WIDTH;
        float scaleY = (float)GetScreenHeight() / (float)SCREEN_HEIGHT;
        float scale = scaleX;
        if (scaleY < scale)
            scale = scaleY;
        float width = (float)SCREEN_WIDTH * scale;
        float height = (float)SCREEN_HEIGHT * scale;
        Rectangle source = {0.0f, 0.0f, (float)SCREEN_WIDTH, -(float)SCREEN_HEIGHT};
        Rectangle dest = {((float)GetScreenWidth() - width) / 2.0f, ((float)GetScreenHeight() - height) / 2.0f, width, height};

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(screen.texture, source, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(screen);
    UnloadTexture(shipTexture);
    UnloadTexture(bulletTexture);
    UnloadTexture(enemySmallTexture);
    UnloadTexture(enemyMediumTexture);
    UnloadTexture(enemyTexture);
    UnloadTexture(riverTexture);
    UnloadTexture(desertTexture);
    UnloadTexture(cloudsTexture);
    UnloadTexture(explosionTexture);
    for (int i = 0; i < BOSS_COUNT; i++)
        UnloadTexture(bossTextures[i]);
    UnloadTexture(heartsTexture);
    UnloadSound(shootSound);
    UnloadSound(explosionSound);
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
