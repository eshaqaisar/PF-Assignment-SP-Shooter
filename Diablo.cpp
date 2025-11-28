#include "raylib.h"
#include <iostream>
#include <fstream>
using namespace std;

//IMAGE MODE SETTING 
//set this to true to use PNG images,false to use original shapes
bool useImages = true; //changes to true when you want images

//FORWARD DECLARATIONS
// (all the functions used in game )keep all your existing forward declarations the same
void InitShip();
void InitProjectiles();
void UpdateGameplay();
void UpdateShip();
void FireWeapon();
void UpdateProjectiles();
void DrawShip();
void DrawProjectiles();
void InitIntruders();
void SpawnIntruders();
void UpdateIntruders();
void CheckCollisions();
void SetLevelDifficulty(int level);
void AdvanceToNextLevel();
void DrawIntruders();
void LoadBestScore();
void SaveBestScore();
void UpdateGameScore(int newScore);
int GetGameScore();
void DrawMenuScreen();
void DrawGameScreen();
void DrawGameOverScreen();
void DrawWinScreen();
void DrawBoundaries();
void DrawSeparator();
void DrawGameUI();
void RestartGame();
void LoadGameImages();    
void UnloadGameImages(); 

//CONSTANTS THAT ARE USED THROUGHOUT THE GAME 
const int screenWidth = 960;
const int screenHeight = 600;
const int playWidth = 720;
const int uiWidth = screenWidth - playWidth;
const int wallWidth = 12;
const int shipWidth = 80;
const int shipHeight = 50;
const int projectileWidth = 8;
const int projectileHeight = 24;
const int maxProjectiles = 50;
const int maxIntruders = 15;
const int maxGameLevel = 5;

// ALL GAME VARIABLES ,no names are changed during the game 
int currentGameState = 0;
int gameDifficulty = 0;
bool gamePaused = false;
int currentScore = 0;
int bestScore = 0;

int shipPositionX, shipPositionY;
int shipLives = 3;
int shipVelocity = 5;
bool doubleWeaponMode = false;
int projectileX[maxProjectiles];
int projectileY[maxProjectiles];
bool projectileActive[maxProjectiles];
int projectileSpeed = 9;
int weaponCooldown = 0;

int intruderX[maxIntruders];
int intruderY[maxIntruders];
int intruderWidth[maxIntruders];
int intruderHeight[maxIntruders];
bool intruderActive[maxIntruders];
int intruderSpeed = 1;
int intruderSpawnTimer = 0;
int baseSpawnInterval = 100;
int currentGameLevel = 1;
int scoreForNextLevel = 1000;
int baseShieldHealth = -1;

//IMAGE VARIABLES
Texture2D shipTexture;
Texture2D projectileTexture;
Texture2D intruderTexture;
bool imagesLoaded = false;

//functions that are used for IMAGE 
void LoadGameImages()
{
    if (!useImages)
        return;
    shipTexture = LoadTexture("ship.png");
    projectileTexture = LoadTexture("bullet.png");
    intruderTexture = LoadTexture("enemy.png");

    //it checks if images are loaded successfully
    if (shipTexture.id != 0 && projectileTexture.id != 0 && intruderTexture.id != 0)
    {
        imagesLoaded = true;
    }
    else
    {
        useImages = false; //it comes back to shapes if images don't load
    }
}

void UnloadGameImages()
{
    if (imagesLoaded)
    {
        UnloadTexture(shipTexture);
        UnloadTexture(projectileTexture);
        UnloadTexture(intruderTexture);
        imagesLoaded = false;
    }
}
//FOR SOUND 
Music bgMusic;
bool musicLoaded = false;

void LoadGameMusic()
{
    bgMusic = LoadMusicStream("bgm.wav");
    PlayMusicStream(bgMusic);
    bgMusic.looping = true;
    SetMusicVolume(bgMusic, 1.0f);
    musicLoaded = true;
}

void UnloadGameMusic()
{
    if (musicLoaded)
    {
        UnloadMusicStream(bgMusic);
        musicLoaded = false;
    }
}

//task of member 1: RENDERING + UI + SCORE SYSTEM 
void LoadBestScore()
{
    ifstream file("highscore.txt");
    if (file)
    {
        file >> bestScore;
    }
}

void SaveBestScore()
{
    ofstream file("highscore.txt");
    if (file)
    {
        file << bestScore;
    }
}

void UpdateGameScore(int newScore)
{
    currentScore = newScore;
    if (currentScore > bestScore)
    {
        bestScore = currentScore;
        SaveBestScore();
    }
}

int GetGameScore()
{
    return currentScore;
}

void DrawMenuScreen()
{
    DrawText("SPACE DEFENDER", screenWidth / 2 - MeasureText("SPACE DEFENDER", 30) / 2, screenHeight / 2 - 100, 30, RAYWHITE);

    if (gameDifficulty == 1)
    {
        DrawText("Press 1 - EASY", screenWidth / 2 - MeasureText("Press 1 - EASY", 20) / 2, screenHeight / 2 - 10, 20, GREEN);
        DrawText("Press 2 - HARD", screenWidth / 2 - MeasureText("Press 2 - HARD", 20) / 2, screenHeight / 2 + 20, 20, LIGHTGRAY);
    }
    else if (gameDifficulty == 2)
    {
        DrawText("Press 1 - EASY", screenWidth / 2 - MeasureText("Press 1 - EASY", 20) / 2, screenHeight / 2 - 10, 20, LIGHTGRAY);
        DrawText("Press 2 - HARD", screenWidth / 2 - MeasureText("Press 2 - HARD", 20) / 2, screenHeight / 2 + 20, 20, RED);
    }
    else
    {
        DrawText("Press 1 - EASY", screenWidth / 2 - MeasureText("Press 1 - EASY", 20) / 2, screenHeight / 2 - 10, 20, LIGHTGRAY);
        DrawText("Press 2 - HARD", screenWidth / 2 - MeasureText("Press 2 - HARD", 20) / 2, screenHeight / 2 + 20, 20, LIGHTGRAY);
    }

    if (gameDifficulty != 0)
    {
        DrawText("Press ENTER to Start", screenWidth / 2 - MeasureText("Press ENTER to Start", 20) / 2, screenHeight / 2 + 80, 20, YELLOW);
    }

    DrawText(TextFormat("Best Score: %d", bestScore), screenWidth / 2 - MeasureText(TextFormat("Best Score: %d", bestScore), 20) / 2, screenHeight - 40, 20, YELLOW);
}

void DrawGameScreen()
{
    DrawBoundaries();
    DrawShip();
    DrawProjectiles();
    DrawIntruders();
    DrawSeparator();
    DrawGameUI();

    if (gamePaused)
    {
        DrawRectangle(0, 0, playWidth, screenHeight, Fade(BLACK, 0.5f));
        DrawText("PAUSED", playWidth / 2 - MeasureText("PAUSED", 40) / 2, screenHeight / 2 - 20, 40, RAYWHITE);
    }
}

void DrawGameOverScreen()
{
    DrawGameScreen();
    DrawRectangle(0, 0, playWidth, screenHeight, Fade(BLACK, 0.7f));
    DrawText("MISSION FAILED", playWidth / 2 - MeasureText("MISSION FAILED", 40) / 2, screenHeight / 2 - 40, 40, RED);
    DrawText("Press ENTER for Main Menu", playWidth / 2 - MeasureText("Press ENTER for Main Menu", 20) / 2, screenHeight / 2 + 10, 20, LIGHTGRAY);
}

void DrawWinScreen()
{
    DrawGameScreen();
    DrawRectangle(0, 0, playWidth, screenHeight, Fade(BLACK, 0.7f));
    DrawText("VICTORY ACHIEVED!", playWidth / 2 - MeasureText("VICTORY ACHIEVED!", 40) / 2, screenHeight / 2 - 40, 40, GREEN);
    DrawText(TextFormat("Final Score: %d", currentScore), playWidth / 2 - MeasureText(TextFormat("Final Score: %d", currentScore), 20) / 2, screenHeight / 2 + 10, 20, RAYWHITE);
    DrawText("Press ENTER for Main Menu", playWidth / 2 - MeasureText("Press ENTER for Main Menu", 20) / 2, screenHeight / 2 + 40, 20, LIGHTGRAY);
}

void DrawBoundaries()
{
    DrawRectangle(0, 0, wallWidth, screenHeight, DARKGRAY);
    DrawRectangle(playWidth - wallWidth, 0, wallWidth, screenHeight, DARKGRAY);
    DrawRectangle(0, screenHeight - 4, playWidth, 4, DARKGRAY);

    if (gameDifficulty == 2 && baseShieldHealth > 0)
    {
        Color shieldColor = GREEN;
        if (baseShieldHealth <= 3) shieldColor = RED;
        else if (baseShieldHealth <= 6) shieldColor = YELLOW;
        DrawRectangle(0, screenHeight - 12, playWidth, 8, shieldColor);
    }
}

void DrawSeparator()
{
    int x = playWidth;
    DrawLine(x, 0, x, screenHeight, LIGHTGRAY);
    DrawRectangle(playWidth + 8, 8, uiWidth - 16, 40, Fade(SKYBLUE, 0.08f));
}

void DrawGameUI()
{
    int x = playWidth + 16;
    int y = 24;

    DrawText("SHIP STATUS", x, y, 18, LIGHTGRAY);
    y += 32;
    DrawText(TextFormat("Best Score: %d", bestScore), x, y, 20, YELLOW);
    y += 34;
    DrawText(TextFormat("Ship Integrity: %d", shipLives), x, y, 20, RED);
    y += 34;

    if (gameDifficulty == 1)
    {
        DrawText("Difficulty: EASY", x, y, 18, WHITE);
    }
    else
    {
        DrawText("Difficulty: HARD", x, y, 18, WHITE);
    }
    y += 34;

    DrawText(TextFormat("Mission Level: %d / %d", currentGameLevel, maxGameLevel), x, y, 18, WHITE);
    y += 34;

    if (currentGameState != 3)
        DrawText(TextFormat("Progress: %d / %d", currentScore, scoreForNextLevel), x, y, 20, GREEN);
    else
        DrawText(TextFormat("Final Score: %d", currentScore), x, y, 20, GREEN);
    y += 34;

    if (gameDifficulty == 2)
    {
        Color shieldColor = GREEN;
        if (baseShieldHealth <= 3)
            shieldColor = RED;
        else if (baseShieldHealth <= 6)
            shieldColor = YELLOW;
        DrawText(TextFormat("Base Shield: %d/10", baseShieldHealth), x, y, 18, shieldColor);
        y += 34;
    }

    DrawText("Ship Controls:", x, y, 16, LIGHTGRAY);
    y += 22;
    DrawText("Left/Right: Maneuver", x, y, 14, LIGHTGRAY);
    y += 18;
    DrawText("Space: Fire Weapons", x, y, 14, LIGHTGRAY);
    y += 18;
    DrawText("P: Pause Mission", x, y, 14, LIGHTGRAY);
}

//task of member 2:GAMEPLAY + SHIP SYSTEM 
void InitShip()
{
    shipPositionX = playWidth / 2 - shipWidth / 2;
    shipPositionY = screenHeight - 80;
    shipVelocity = 5;
    shipLives = 3;
    doubleWeaponMode = false;
}

void InitProjectiles()
{
    for (int i = 0; i < maxProjectiles; i++)
    {
        projectileActive[i] = false;
    }
}

void UpdateGameplay()
{
    if (IsKeyPressed(KEY_P))
        gamePaused = !gamePaused;
    if (gamePaused)
        return;
    if (weaponCooldown > 0)
        weaponCooldown--;

    UpdateShip();
    UpdateProjectiles();
    SpawnIntruders();
    UpdateIntruders();
    CheckCollisions();
}

void UpdateShip()
{
    if (IsKeyDown(KEY_LEFT))
        shipPositionX -= shipVelocity;
    if (IsKeyDown(KEY_RIGHT))
        shipPositionX += shipVelocity;

    int leftBoundary = wallWidth;
    int rightBoundary = playWidth - wallWidth - shipWidth;
    if (shipPositionX < leftBoundary)
        shipPositionX = leftBoundary;
    if (shipPositionX > rightBoundary)
        shipPositionX = rightBoundary;

    if (IsKeyDown(KEY_SPACE) && weaponCooldown <= 0)
    {
        weaponCooldown = (gameDifficulty == 1) ? 18 : 12;
        FireWeapon();
    }

    doubleWeaponMode = (shipLives == 1);
}

void FireWeapon()
{
    if (!doubleWeaponMode)

    {
        for (int i = 0; i < maxProjectiles; i++) {
            if (!projectileActive[i])
            {
                projectileActive[i] = true;
                projectileX[i] = shipPositionX + shipWidth / 2 - projectileWidth / 2;
                projectileY[i] = shipPositionY - projectileHeight;
                break;
            }
        }
    }
    else
    {
        int shotsFired = 0;
        for (int i = 0; i < maxProjectiles && shotsFired < 2; i++)
        {
            if (!projectileActive[i])
            {
                projectileActive[i] = true;
                projectileY[i] = shipPositionY - projectileHeight;
                if (shotsFired == 0) projectileX[i] = shipPositionX + 8;
                else projectileX[i] = shipPositionX + shipWidth - 8 - projectileWidth;
                shotsFired++;
            }
        }
    }
}

void UpdateProjectiles()
{
    for (int i = 0; i < maxProjectiles; i++)
    {
        if (projectileActive[i])
        {
            projectileY[i] -= projectileSpeed;
            if (projectileY[i] + projectileHeight < 0) projectileActive[i] = false;
        }
    }
}

void DrawShip()
{
    if (useImages && imagesLoaded)
    {
        Rectangle srcRec = { 0.0f, 0.0f, (float)shipTexture.width, (float)shipTexture.height };
        Rectangle destRec = { (float)shipPositionX, (float)shipPositionY, (float)shipWidth, (float)shipHeight };
        Vector2 origin = { 0.0f, 0.0f };
        DrawTexturePro(shipTexture, srcRec, destRec, origin, 0.0f, WHITE);
    }
    else
    {
        DrawRectangle(shipPositionX, shipPositionY, shipWidth, shipHeight, BLUE);
        DrawRectangle(shipPositionX + shipWidth / 2 - 4, shipPositionY - 8, 8, 8, SKYBLUE);
        DrawRectangle(shipPositionX + 8, shipPositionY + 5, 8, shipHeight - 10, ORANGE);
        DrawRectangle(shipPositionX + shipWidth / 2 - 2, shipPositionY + 8, 4, shipHeight - 12, YELLOW);
    }
}
void DrawProjectiles()
{
    for (int i = 0; i < maxProjectiles; i++)
    {
        if (projectileActive[i])

        {
            if (useImages && imagesLoaded)
            {
                Rectangle srcRec = { 0.0f, 0.0f, (float)projectileTexture.width, (float)projectileTexture.height };
                Rectangle destRec = { (float)projectileX[i], (float)projectileY[i], (float)projectileWidth, (float)projectileHeight };
                Vector2 origin = { 0.0f, 0.0f };
                DrawTexturePro(projectileTexture, srcRec, destRec, origin, 0.0f, WHITE);
            }
            else
            {
                DrawRectangle(projectileX[i], projectileY[i], projectileWidth, projectileHeight, YELLOW);
            }
        }
    }
}
//task of member 3:INTRUDERS + DIFFICULTY SYSTEM 
void InitIntruders()
{
    for (int i = 0; i < maxIntruders; i++)
    {
        intruderActive[i] = false;
        intruderY[i] = -200;
        intruderWidth[i] = 50 + GetRandomValue(-8, 15);
        intruderHeight[i] = 50 + GetRandomValue(-8, 15);
    }
    intruderSpawnTimer = 60;
}
//for spawning intruders at random positions and for scaling
void SpawnIntruders()
{
    intruderSpawnTimer--;
    if (intruderSpawnTimer <= 0)
    {
        intruderSpawnTimer = baseSpawnInterval + GetRandomValue(-20, 20);
        for (int i = 0; i < maxIntruders; i++)
        {
            if (!intruderActive[i])
            {
                intruderActive[i] = true;
                intruderWidth[i] = 50 + GetRandomValue(-8, 15);  
                intruderHeight[i] = 50 + GetRandomValue(-8, 15);
                intruderX[i] = GetRandomValue(wallWidth, playWidth - wallWidth - intruderWidth[i]);
                intruderY[i] = -intruderHeight[i];
                break;
            }
        }
    }
}

void UpdateIntruders()
{
    for (int i = 0; i < maxIntruders; i++)
    {
        if (!intruderActive[i]) continue;

        intruderY[i] += intruderSpeed;

        if (intruderY[i] > screenHeight)
        {
            intruderActive[i] = false;
        }

        if (gameDifficulty == 2 && baseShieldHealth > 0)
        {
            int baseTop = screenHeight - 12;
            if (intruderY[i] + intruderHeight[i] >= baseTop)
            {
                intruderActive[i] = false;
                baseShieldHealth--;
            }
        }
    }
}

void CheckCollisions()
{
    //when projectiles hit intruders
    for (int p = 0; p < maxProjectiles; p++)
    {
        if (!projectileActive[p])
            continue;

        for (int i = 0; i < maxIntruders; i++)
        {
            if (!intruderActive[i])
                continue;

            //use the actual width/height from the game logic,not from texture dimensions
            bool collision = (projectileX[p] < intruderX[i] + intruderWidth[i]) &&
                (projectileX[p] + projectileWidth > intruderX[i]) &&
                (projectileY[p] < intruderY[i] + intruderHeight[i]) &&
                (projectileY[p] + projectileHeight > intruderY[i]);

            if (collision)
            {
                projectileActive[p] = false;
                intruderActive[i] = false;
                UpdateGameScore(GetGameScore() + 100);

                if (currentScore >= scoreForNextLevel)
                {
                    AdvanceToNextLevel();
                }
                break;
            }
        }
    }

    //when intruders hit ship
    for (int i = 0; i < maxIntruders; i++)
    {
        if (!intruderActive[i])
            continue;

        bool collision = (shipPositionX < intruderX[i] + intruderWidth[i]) &&
            (shipPositionX + shipWidth > intruderX[i]) &&
            (shipPositionY < intruderY[i] + intruderHeight[i]) &&
            (shipPositionY + shipHeight > intruderY[i]);

        if (collision)
        {
            intruderActive[i] = false;
            shipLives--;
            if (shipLives <= 0)
                currentGameState = 2;
            break;
        }
    }

    if (gameDifficulty == 2 && baseShieldHealth <= 0)
        currentGameState = 2;
}


void SetLevelDifficulty(int level)
{
    int baseIntruderSpeed = 2;
    int baseSpawnRate = 100;
    int baseProjectileSpeed = 9;

    if (gameDifficulty == 2)
    {
        baseIntruderSpeed = 4;
        baseSpawnRate = 60;
        baseProjectileSpeed = 12;
    }

    intruderSpeed = baseIntruderSpeed + (level - 1);
    baseSpawnInterval = baseSpawnRate - (level - 1) * 8;
    projectileSpeed = baseProjectileSpeed;

    if (baseSpawnInterval < 20)
        baseSpawnInterval = 20;
}

void AdvanceToNextLevel()
{
    currentGameLevel++;
    if (currentGameLevel > maxGameLevel)
    {
        currentGameState = 3;
    }
    else
    {
        scoreForNextLevel = currentGameLevel * 1000;
        SetLevelDifficulty(currentGameLevel);
        InitProjectiles();
        InitIntruders();
        UpdateGameScore(GetGameScore() + 500);
    }
}

void DrawIntruders()
{
    for (int i = 0; i < maxIntruders; i++)
    {
        if (intruderActive[i])
        {
            if (useImages && imagesLoaded)
            {
                Rectangle srcRec = { 0.0f, 0.0f, (float)intruderTexture.width, (float)intruderTexture.height };
                Rectangle destRec = { (float)intruderX[i], (float)intruderY[i], (float)intruderWidth[i], (float)intruderHeight[i] };
                Vector2 origin = { 0.0f, 0.0f };
                DrawTexturePro(intruderTexture, srcRec, destRec, origin, 0.0f, WHITE);
            }
            else
            {
                DrawRectangle(intruderX[i], intruderY[i], intruderWidth[i], intruderHeight[i], MAROON);
                DrawRectangle(intruderX[i] + 4, intruderY[i] + 4, intruderWidth[i] - 8, intruderHeight[i] - 8, RED);
            }
        }
    }
}
//all functions are defined above this line and now main function
int main() {
    InitWindow(screenWidth, screenHeight, "Space Defender - Team Mission");
    SetTargetFPS(60);
    //load images if image mode is enabled
    InitAudioDevice();
    LoadGameImages();
    LoadGameMusic();

    LoadBestScore();
    InitShip();
    InitProjectiles();
    InitIntruders();

    while (!WindowShouldClose())
    {

        if (musicLoaded) UpdateMusicStream(bgMusic);

        if (currentGameState == 0)
        {
            if (IsKeyPressed(KEY_ONE))
                gameDifficulty = 1;
            if (IsKeyPressed(KEY_TWO))
                gameDifficulty = 2;
            if (IsKeyPressed(KEY_ENTER) && (gameDifficulty == 1 || gameDifficulty == 2))
            {
                RestartGame();
            }
        }
        else if (currentGameState == 1)
        {
            UpdateGameplay();
        }
        else if (currentGameState == 2 || currentGameState == 3)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                currentGameState = 0;
                gameDifficulty = 0;
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        if (currentGameState == 0) DrawMenuScreen();
        else if (currentGameState == 1) DrawGameScreen();
        else if (currentGameState == 2) DrawGameOverScreen();
        else if (currentGameState == 3) DrawWinScreen();

        EndDrawing();
    }

    //clean up all the images before closing
    UnloadGameImages();
    UnloadGameMusic();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
//function to restart the game
void RestartGame()
{
    InitShip();
    InitProjectiles();
    InitIntruders();
    UpdateGameScore(0);
    currentGameLevel = 1;
    scoreForNextLevel = 1000;

    if (gameDifficulty == 2)
        baseShieldHealth = 10;
    else
        baseShieldHealth = -1;

    SetLevelDifficulty(currentGameLevel);
    currentGameState = 1;
    gamePaused = false;
}