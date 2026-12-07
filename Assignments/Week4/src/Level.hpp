#pragma once
#include "Parallax.hpp"
#include "raylib.h"
#include "Player.hpp"
#include <vector>
#include <memory>
#include <string>
#include "Collectible.hpp"
#include "Bonus.hpp"
#include "Enemy.hpp"
#include "Platform.hpp"

struct Level
{
    Vector2 position;
    Texture2D environmentTexture;
    std::vector<ParallaxLayer> bgLayers;
    std::vector<Platform> platforms;

    int score;
    Vector2 goalPosition;

    std::vector<std::unique_ptr<Collectible>> collectibles;
    std::vector<Enemy> enemies;

    std::string name;

    Level(Vector2 goalPosition);
    virtual ~Level();

    void CheckPlatformCollisions(Player &player, float deltaTime);
    Bonus CheckCollision(Rectangle playerRect);
    void Update(float deltaTime, Player &player);
    void DrawBackground() const;
    void DrawForeground() const;

    virtual void Load() = 0;
    virtual void Unload();

    bool IsComplete(Player &player);
    bool IsPlayerOnScreen(Player &player);

    std::string GetName() const;
};