#include "include/raylib.h"
#include "include/Player.h"
#include "include/Bullet.h"
#include "include/Enemy.h"
#include "include/EnemyManager.h"
#include "include/resource_dir.h"
#include "include/Leaderboard.h"
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

typedef enum GameScreen { LOGO = 0, TITLE, GAMEPLAY, ENDING } GameScreen;

int main ()
{
    bool isGameOver = false;
    int screenWidth = 1920;
    int screenHeight = 1080;
    GameScreen currentScreen = LOGO;
    EnemyManager enemyManager(screenWidth, screenHeight);
    int frameCounter = 0;

    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(screenWidth, screenHeight, "Hello Raylib");
    #ifdef __EMSCRIPTEN__
    EM_ASM({
        window.addEventListener("keydown", function(e) {
            if (["ArrowUp","ArrowDown","ArrowLeft","ArrowRight"," "].includes(e.key)) {
                e.preventDefault();
            }
        }, { passive: false });
    });
#endif
    SetTargetFPS(60);
    Leaderboard::FetchTop10();
    
	InitAudioDevice();
	Sound laser = LoadSound("resources/laser.mp3");
	Sound explosion = LoadSound("resources/explosion.mp3");
	Music music = LoadMusicStream("resources/Rough10.mp3");
	music.looping = true;
    Texture2D background = LoadTexture("resources/blueSky_background.jpg");
    Texture2D midground = LoadTexture("resources/clouds_midground.png");
    Texture2D foreground = LoadTexture("resources/fog_foreground.png");

    float scrollingBack = 0.0f;
    float scrollingMid = 0.0f;
    float scrollingFore = 0.0f;

    Player player {0, screenHeight / 2, 1};
    std::vector<Bullet> bullets;
	std::vector<Bullet> enemyBullets;
	Player::LoadPlayerTexture();
    Enemy::LoadEnemyTexture();
    Bullet::LoadBulletTexture();
    srand(time(NULL));
	PlayMusicStream(music);
	//std::string health = playerHealth.toString();
    int enemySpawnTimer = 0;
    int enemySpawnInterval = 120;
    int score = 0;
    while (!WindowShouldClose())
    {
		
        scrollingBack -= 0.1f;
        scrollingMid -= 0.5f;
        scrollingFore -= 1.0f;

        if (scrollingBack <= -background.width * 2) scrollingBack = 0;
        if (scrollingMid <= -midground.width * 2) scrollingMid = 0;
        if (scrollingFore <= -foreground.width * 2) scrollingFore = 0;

        BeginDrawing();

        switch(currentScreen)
        {
            case LOGO:
                frameCounter++;
                DrawText("LOGO SCREEN", 20, 20, 40, LIGHTGRAY);
                DrawText("WAIT for 3 SECONDS...", 290, 220, 20, GRAY);
                if (frameCounter > 60) {
                    currentScreen = TITLE;
                }
                break;

            case TITLE:
    Leaderboard::UpdateNameInput();

    DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);
    DrawText("TITLE SCREEN", 20, 20, 40, DARKGREEN);
    Leaderboard::DrawNameInput(screenWidth / 2 - 200, screenHeight / 2 - 40);
    DrawText("PRESS ENTER TO START", screenWidth / 2 - 150, screenHeight / 2 + 40, 24, DARKGREEN);

    if (IsKeyPressed(KEY_ENTER)) {
        currentScreen = GAMEPLAY;
    }
    break;

            case GAMEPLAY:
                ClearBackground(GetColor(0x052c46ff));
                
				UpdateMusicStream(music);  
                // background image
                DrawTextureEx(background, { scrollingBack, 20 }, 0.0f, 2.0f, WHITE);
                DrawTextureEx(background, { background.width * 2 + scrollingBack, 20 }, 0.0f, 2.0f, WHITE);
                DrawTextureEx(midground, { scrollingMid, 20 }, 0.0f, 2.0f, WHITE);
                DrawTextureEx(midground, { midground.width * 2 + scrollingMid, 20 }, 0.0f, 2.0f, WHITE);
                DrawTextureEx(foreground, { foreground.width * 2 + scrollingFore, 70 }, 0.0f, 2.0f, WHITE);

                
                // Player movement and images
                player.move();
                player.draw();

                // Bullet
                if (IsKeyPressed(KEY_SPACE)) {
                    bullets.emplace_back(player.getPosX() + 100, player.getPosY(), 10);
					PlaySound(laser);
                }

                //Updates and bullet images
                for (Bullet& bullet : bullets) {
                    bullet.update();
                    bullet.draw();
                }

                bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                    [screenWidth](const Bullet& b) {
                        return !b.isActive() || b.getX() > screenWidth;
                    }), bullets.end());

                enemyManager.update();
                enemyManager.handleEnemyShooting(enemyBullets, player);
                enemyManager.drawBullets(enemyBullets);
                enemyManager.handleBulletCollisions(bullets, explosion);
                isGameOver = enemyManager.handlePlayerHit(player, enemyBullets, explosion);
                if (isGameOver)   {
    Leaderboard::SubmitScore(Leaderboard::PlayerName(), enemyManager.getKills());
    currentScreen = ENDING;
}                 
				
                score = enemyManager.getKills();
                
                DrawText(("Score: " + std::to_string(score)).c_str(), 30, 20, 50, BLACK); 

                break;
                
            case ENDING:
    ClearBackground(RED);
    DrawText("GAME OVER", screenWidth / 2 - 100, screenHeight / 2, 50, BLACK);
    DrawText("Press R to Restart", screenWidth / 2 - 120, screenHeight / 2 + 60, 20, BLACK);
    DrawText("Press T to Change Name", screenWidth / 2 - 140, screenHeight / 2 + 85, 20, BLACK);
    DrawText(("Total Score: " + std::to_string(score)).c_str(), screenWidth / 2 - 120, screenHeight / 2 + 110, 20, BLACK);
    Leaderboard::Draw(screenWidth / 2 - 200, screenHeight / 2 + 150);

    if (IsKeyPressed(KEY_R)) {
        player = Player{0, screenHeight / 2, 1};
        Player::LoadPlayerTexture();
        isGameOver = false;
        enemyManager.resetKills();
        bullets.clear();
        enemyBullets.clear();
        currentScreen = GAMEPLAY;
    }

    if (IsKeyPressed(KEY_T)) {
        player = Player{0, screenHeight / 2, 1};
        Player::LoadPlayerTexture();
        isGameOver = false;
        enemyManager.resetKills();
        bullets.clear();
        enemyBullets.clear();
        Leaderboard::ClearNameInput();
        currentScreen = TITLE;
    }
    break;
            default:
    
                break;
        }

        EndDrawing();
    }

    // Cleanup
    UnloadTexture(background);
    UnloadTexture(midground);
    UnloadTexture(foreground);
	UnloadMusicStream(music);
    UnloadSound(laser);
    UnloadSound(explosion);
	CloseAudioDevice();
	Player::UnloadPlayerTexture();
    Enemy::UnloadEnemyTexture();
    Bullet::UnloadBulletTexture();
    CloseWindow();

    return 0;
}
