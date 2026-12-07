#include "Game.hpp" 
#include "raylib.h"
#include "Player.hpp"
#include "Config.hpp"
#include "levels/Level1.hpp"
// #include "Level2.hpp"

Game::Game()
    : shouldClose(false), currentLevelIndex(0), score(0), state(GameState::Playing)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Week 4 Game");
    SetTargetFPS(60);

    player = std::make_unique<Player>();

    levels[0] = std::make_unique<Level1>();
    // levels[1] = std::make_unique<Level2>("Level 2");
    currentLevel = levels[0].get();
    currentLevel->Load();
    
    // Reset player to initial state
    ResetPlayer();
    // Setup camera
    ResetCamera();
}

void Game::ResetCamera()
{
    camera.target = { 0, 0 };
    camera.offset = { SCREEN_WIDTH / 3.0f, SCREEN_HEIGHT / 3.0f };
    camera.rotation = 0.0f;
    camera.zoom = 2.0f;
}

void Game::ResetPlayer()
{
    player->Reset();
}

Game::~Game()
{
    levels.clear();
    player.reset();
    CloseWindow();
}

void Game::Update(float deltaTime)
{
    // Closing condition
    if(IsKeyPressed(KEY_ESCAPE))
    {
        shouldClose = true;
    }

    if(IsKeyPressed(KEY_P))
    {
        if(state == GameState::Paused)
            state = GameState::Playing;
        else if(state == GameState::Playing)
            state = GameState::Paused;
    }

    if(state == GameState::GameOver)
    {
        if(IsKeyPressed(KEY_R))   
        {
            state = GameState::Playing;
            currentLevelIndex = 0;
            currentLevel = levels[currentLevelIndex].get();
            ResetPlayer();
            ResetCamera();
        }
    }

    // Check if the player has reached the goal
    if(currentLevel->IsComplete(*player) && state == GameState::Playing)
    {
        state = GameState::Victory;
        // Apply the score from the current level to the total score
        score += currentLevel->score;
    }

    // If we won the level, wait for the player to press ENTER to proceed to the next level
    if(state == GameState::Victory)
    {
        if(IsKeyPressed(KEY_ENTER))
        {
            state = GameState::Playing;
            currentLevelIndex++;
            if(currentLevelIndex >= levels.size())
                currentLevelIndex = 0; // Reset to first level if index exceeds available levels

            // Unload the current level before loading the next one
            currentLevel->Unload();
            // Selecting the new level
            currentLevel = levels[currentLevelIndex].get();
            // Loading the new level
            currentLevel->Load();

            // Reset camera
            ResetCamera();
            ResetPlayer();
        }
    }

    if(state != GameState::Playing)
    {
        return;
    }

    // Update the player
    player->Update(deltaTime);

    camera.target = { player->position.x, player->position.y };

    currentLevel->Update(deltaTime, *player);

    // Check collision with collectibles and apply bonuses
    Bonus bonus = currentLevel->CheckCollision(player->GetBoundingBox());
    score += bonus.scoreBonus;
    player->Heal(bonus.healthBonus);

    // Check platform collisions    
    currentLevel->CheckPlatformCollisions(*player, deltaTime);

    // Check if the player is still on screen, if not, set game over
    if(!currentLevel->IsPlayerOnScreen(*player))
    {
        state = GameState::GameOver;
    }

    // Check if the player is alive
    if(!player->IsAlive())
    {
        state = GameState::GameOver;
    }

}

void Game::Draw() const
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    currentLevel->DrawBackground();

    BeginMode2D(camera);

    currentLevel->DrawForeground();
    player->Draw();

    EndMode2D();

    DrawUI();   

    EndDrawing();
}

bool Game::ShouldClose() const
{
    return shouldClose;
}

void Game::DrawUI() const
{
    // Draw score
    DrawText(TextFormat("Score: %d", score + currentLevel->score), 10, 10, 20, BLACK);

    // Draw current level name
    DrawText(TextFormat("Level: %s", currentLevel->GetName().c_str()), 10, 40, 20, BLACK);

    // Draw player health
    DrawText(TextFormat("Health: %d/%d", player->GetCurrentHealth(), player->GetMaxHealth()), 10, 70, 20, BLACK);

    // Draw gameover state
    if(state == GameState::GameOver)
    {
        DrawText("Game Over! Press R to Restart", GetScreenWidth() / 2 - MeasureText("Game Over! Press R to Restart", 48) / 2, GetScreenHeight() / 2 - 24, 48, RED);
    }
    // Draw paused state
    if(state == GameState::Paused)
    {
        DrawText("Game Paused! Press P to Resume", GetScreenWidth() / 2 - MeasureText("Game Paused! Press P to Resume", 48) / 2, GetScreenHeight() / 2 - 24, 48, YELLOW);
    }

    if(state == GameState::Victory)
    {
        DrawText("Victory! Press ENTER to Continue", GetScreenWidth() / 2 - MeasureText("Victory! Press ENTER to Continue", 48) / 2, GetScreenHeight() / 2 - 24, 48, GREEN);
    }
}
