#pragma once

#include "raylib.h"

struct Player;

struct Enemy {
    Vector2 position;
    Vector2 startPos;
    float patrolDistance;
    float speed;
    float width, height;
    bool alive;
    int health;
    Texture2D spriteSheet;

    Enemy(float x, float y, float patrolDist);

    void Update(float deltaTime, Player &player);

    void Draw() const;

    Rectangle GetBounds() const;
};