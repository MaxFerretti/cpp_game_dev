#include "Player.hpp"
#include "Animation.hpp"
#include "Config.hpp"
#include <string>
#include <vector>
#include "Level.hpp"
#include "raylib.h"

Player::Player()
    : position({0, 0}), velocity({0, 0}), width(80), height(80), facingRight(true), isGrounded(false), canAttack(true), state(PlayerState::Idle), maxHealth(5), health(maxHealth)
{
    spriteSheet = LoadTexture("assets/character_sprite.png"); 

    const int playerSize = 170;

    // Initialize animations
    animations["Idle"]      = new Animation(0, 0 * playerSize, playerSize, playerSize, 4);
    animations["Running"]   = new Animation(0, 1 * playerSize, playerSize, playerSize, 6);
    animations["Jumping"]   = new Animation(0, 2 * playerSize, playerSize, playerSize, 11);
    animations["Attacking"] = new Animation(0, 3 * playerSize, playerSize, playerSize, 4);

    currentAnimation = animations["Idle"];
}

Player::~Player()
{
    for (auto &pair : animations)
    {
        delete pair.second;
    }

    UnloadTexture(spriteSheet);
}

void Player::Reset()
{
    position = {0, 0};
    velocity = {0, 0};
    facingRight = true;
    isGrounded = false;
    canAttack = true;
    state = PlayerState::Idle;
    health = maxHealth;
    currentAnimation = animations["Idle"];
}

void Player::Update(float deltaTime)
{
    velocity.x = 0; 

    // Handle inputs
    if (IsKeyDown(KEY_RIGHT))
    {
        velocity.x = 200;
        facingRight = true;

        if(isGrounded && state != PlayerState::Attacking)
            state = PlayerState::Running;
    }
    else if (IsKeyDown(KEY_LEFT))
    {
        velocity.x = -200;
        facingRight = false;
        if(isGrounded && state != PlayerState::Attacking)
            state = PlayerState::Running;
    } else if(state == PlayerState::Running)
    {
        // If I was running but no movement keys are pressed, go to idle state
        state = PlayerState::Idle;
    }

    if(IsKeyDown(KEY_LEFT_CONTROL) && canAttack) // ATTACK
    {
        state = PlayerState::BeginningAttack;
    }

    // Outside the "else" because we can jump AND move at the same time
    if (IsKeyPressed(KEY_UP) && isGrounded && state != PlayerState::Attacking)
    {
        velocity.y = -500;
        isGrounded = false;
        state = PlayerState::Jumping;
    }

    // Apply gravity
    velocity.y += GRAVITY * deltaTime;

    // Update position
    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;


    // Update the current animation
    currentAnimation->Update(deltaTime);

    // Set the animation based on the current state
    switch (state)
    {
    case PlayerState::Idle:
        canAttack = true;
        currentAnimation = animations["Idle"];
        break;
    case PlayerState::Running:
        canAttack = true;
        currentAnimation = animations["Running"];
        break;
    case PlayerState::Jumping:
        canAttack = true;
        currentAnimation = animations["Jumping"];
        break;
    case PlayerState::BeginningAttack:
        canAttack = false;
        currentAnimation = animations["Attacking"];
        currentAnimation->Reset();
        state = PlayerState::Attacking;
        break;
    case PlayerState::Attacking:
        currentAnimation = animations["Attacking"];
        if(currentAnimation->IsFinished())
            state = PlayerState::Idle;
        break;
    default:
        break;
    }
}

void Player::Draw() const
{
    Rectangle frame = currentAnimation->GetCurrentFrame();
    if(!facingRight)
    {
        frame.width = -frame.width; // Flip the frame horizontally for facing left
    }

    Vector2 origin = {0, 0}; // Set the origin for drawing the texture
    Rectangle dest = GetBoundingBox();

    DrawTexturePro(spriteSheet, frame, dest, origin, 0.0f, WHITE);
}

Rectangle Player::GetBoundingBox() const
{
    return {position.x, position.y, (float)width, (float)height};
}

int Player::GetCurrentHealth() const
{
    return health;
}

int Player::GetMaxHealth() const
{
    return maxHealth;
}

Rectangle Player::GetAttackHitbox() const
{
    if(state != PlayerState::Attacking)
        return {0, 0, 0, 0}; // No attack hitbox if not attacking

    float attackWidth = 50.0f; // Example attack hitbox width
    float attackHeight = 50.0f; // Example attack hitbox height
    float attackX = facingRight ? position.x + width : position.x - attackWidth;
    float attackY = position.y + (height - attackHeight) / 2.0f;

    return {attackX, attackY, attackWidth, attackHeight};
}

void Player::Heal(int amount)
{
    health += amount;
    if(health > maxHealth)
        health = maxHealth;
}

void Player::TakeDamage(int amount)
{
    health -= amount;
    if(health < 0)
        health = 0;
}

bool Player::IsAlive() const
{
    return health > 0;
}   