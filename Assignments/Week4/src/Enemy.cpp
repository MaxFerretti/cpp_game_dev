#include "Enemy.hpp"
#include "Player.hpp"   
#include <cmath>

Enemy::Enemy(float x, float y, float patrolDist = 100)
    : position({x, y}), startPos({x, y}), patrolDistance(patrolDist), speed(50), width(80), height(80), alive(true), health(2) 
{
    // Load the same sprite sheet as the player
    // It's a waste of memory to load a separate sprite sheet for each enemy, but for simplicity we'll do it here.
    spriteSheet = LoadTexture("assets/character_sprite.png"); 
}

void Enemy::Update(float deltaTime, Player &player) 
{
  if (!alive)
    return;

  // Simple patrol AI
  float offset = std::sin(GetTime() * speed * 0.01) * patrolDistance;
  position.x = startPos.x + offset;

  // Check if hit by player attack
  if (player.state == PlayerState::Attacking && CheckCollisionRecs(GetBounds(), player.GetAttackHitbox())) 
  {
    health--;

    if (health <= 0)
      alive = false;
  }

  // Damage player on contact
  if (CheckCollisionRecs(GetBounds(), player.GetBoundingBox())) 
  {
    player.TakeDamage(1);
    // Push player back
    if (player.position.x < position.x) 
    {
      player.position.x -= 50;
    } else 
    {
      player.position.x += 50;
    }
  }
}

void Enemy::Draw() const {
  if (!alive)
    return;
  
  const int playerSize = 170;

  Rectangle source = {0, playerSize * 4, playerSize, playerSize}; 
  Rectangle dest = {position.x, position.y, width, height};

  // To distinguish enemies from the player, we draw them in red
  DrawTexturePro(spriteSheet, source, dest, {0, 0}, 0, RED);
}

Rectangle Enemy::GetBounds() const {
  return {position.x, position.y, width, height};
}