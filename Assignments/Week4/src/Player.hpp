#pragma once

#include "raylib.h"
#include "Animation.hpp"
#include <unordered_map>
#include <string>

enum class PlayerState
{
    Idle,
    Running,
    Jumping,
    BeginningAttack,
    Attacking
};

struct Level;

struct Player
{
    Vector2 position;
    Vector2 velocity;

    int width, height;

    bool facingRight;
    bool isGrounded;
    bool canAttack;
    
    int maxHealth;
    int health;

    PlayerState state;
    Animation* currentAnimation;

    Texture2D spriteSheet;

    std::unordered_map<std::string, Animation*> animations;

    Player();
    ~Player();

    void Reset();

    void Update(float deltaTime);
    void Draw() const;

    Rectangle GetBoundingBox() const;

    int GetCurrentHealth() const;
    int GetMaxHealth() const;

    Rectangle GetAttackHitbox() const;    

    void Heal(int amount);
    void TakeDamage(int amount);
    bool IsAlive() const;   
};