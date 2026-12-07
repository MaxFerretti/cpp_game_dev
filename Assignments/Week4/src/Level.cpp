#include "Level.hpp"
#include <memory>

Level::Level(Vector2 goalPosition) : position({0, 0}), goalPosition(goalPosition), score(0)
{

}

Level::~Level()
{
    Unload();
}

void Level::Unload()
{
    for (auto &layer : bgLayers)
    {
        UnloadTexture(layer.texture);
    }

    platforms.clear();
    collectibles.clear();
    enemies.clear();
}

void Level::CheckPlatformCollisions(Player &player, float deltaTime)
{
    // Check collision with each collider
    for (const auto &collider : platforms)
    {
        if (CheckCollisionRecs(player.GetBoundingBox(), collider.rect))
        {
            // Landing on top
            if(player.velocity.y >= 0 && player.position.y + player.height <= (collider.rect.y + player.velocity.y * deltaTime + 5.0f))
            {
                player.position.y = collider.rect.y - player.height; // Adjust position to be on top of the platform
                player.velocity.y = 0;
                player.isGrounded = true;

                if(player.state == PlayerState::Jumping)
                    player.state = PlayerState::Idle;
            }
            // Hitting head on the bottom of a platform
            else if(player.velocity.y < 0 && player.position.y >= collider.rect.y + collider.rect.height - player.velocity.y * deltaTime)
            {
                player.position.y = collider.rect.y + collider.rect.height; // Adjust position to be below the platform
                player.velocity.y = 0;
            }
            // Hitting the sides of a platform
            else if(player.position.x + player.width > collider.rect.x && player.position.x < collider.rect.x + collider.rect.width)
            {
                if(player.velocity.x > 0)
                {
                    player.position.x = collider.rect.x - player.width; // Adjust position to the left of the platform
                }
                else if(player.velocity.x < 0)
                {
                    player.position.x = collider.rect.x + collider.rect.width; // Adjust position to the right of the platform
                }
                player.velocity.x = 0;
            }
           

            // Screen boundaries
            if(player.position.x < 0)
            {
                player.position.x = 0;
                player.velocity.x = 0;
            }
            else if(player.position.x + player.width > GetScreenWidth())
            {
                player.position.x = GetScreenWidth() - player.width;
                player.velocity.x = 0;
            } 
        }
    }
}

bool Level::IsPlayerOnScreen(Player &player)
{
    return player.position.x + player.width > 0 && player.position.x < GetScreenWidth() &&
           player.position.y + player.height > 0 && player.position.y < GetScreenHeight();
}



Bonus Level::CheckCollision(Rectangle playerRect)
{
    Bonus bonus;
    for (auto &collectible : collectibles)
    {
        if (collectible->Hit(playerRect))
        {
            Bonus collectedBonus = collectible->Collect();
            bonus.scoreBonus += collectedBonus.scoreBonus;
            bonus.healthBonus += collectedBonus.healthBonus;
            
            score += collectedBonus.scoreBonus;
        }
    }

    return bonus;
}

void Level::Update(float deltaTime, Player &player)
{
    for (auto &collectible : collectibles)
    {
        collectible->Update(deltaTime);
    }

    for (auto &platform : platforms)
    {
        platform.Update(deltaTime);
    }

    for(auto &enemy : enemies)
    {
        enemy.Update(deltaTime, player);
    }

    // Handle parallax background layers
    for (auto &layer : bgLayers)
    {
        layer.offsetX = -player.position.x * layer.speed;
    }
}

void Level::DrawBackground() const
{
    // Draw parallax background layers
    for (const auto &layer : bgLayers)
    {
        float x = fmod(layer.offsetX, layer.texture.width);
        DrawTexture(layer.texture, x, 0, WHITE);
        DrawTexture(layer.texture, x + layer.texture.width, 0, WHITE);    
    }
}

void Level::DrawForeground() const
{
    // Draw collectibles
    for (const auto &collectible : collectibles)
    {
        collectible->Draw(environmentTexture);
    }

    // Draw enemies
    for (const auto &enemy : enemies)
    {
        enemy.Draw();
    }

    // Draw platforms from environment sprite
    for (const auto &plat : platforms) 
    {
        plat.Draw(environmentTexture);
    }
}

bool Level::IsComplete(Player &player)
{
    return player.position.x >= goalPosition.x && player.position.y >= goalPosition.y;
}


std::string Level::GetName() const
{
    return name;
}


