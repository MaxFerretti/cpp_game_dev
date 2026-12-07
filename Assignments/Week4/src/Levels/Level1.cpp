#include "Level1.hpp"
#include "Collectibles/GoldCollectible.hpp"
#include "Collectibles/PotionCollectible.hpp"
#include <memory>

Level1::Level1() : Level({2500, 350})    
{
    name = "Arcane forest - Act 1";
}

Level1::~Level1()
{
    Unload();
}

void Level1::Load()
{
    platforms.clear();
    collectibles.clear();
    enemies.clear();
    environmentTexture = LoadTexture("assets/environment_sprite.png");


    // Background layers
    bgLayers.clear();
    bgLayers.push_back({LoadTexture("assets/bg_05.png"), 0.1f, 0});
    bgLayers.push_back({LoadTexture("assets/bg_04.png"), 0.3f, 0});
    bgLayers.push_back({LoadTexture("assets/bg_03.png"), 0.6f, 0});
    bgLayers.push_back({LoadTexture("assets/bg_02.png"), 0.7f, 0});
    bgLayers.push_back({LoadTexture("assets/bg_01.png"), 0.8f, 0});

    // Ground platforms
    platforms.push_back(Platform{0, 600, 800, 120, 0.0f});
    platforms.push_back(Platform{900, 550, 400, 120, 0.0f});
    platforms.push_back(Platform{1400, 500, 300, 120, 0.0f});
    platforms.push_back(Platform{1800, 450, 200, 20, 0.0f});
    platforms.push_back(Platform{2100, 400, 200, 20, 0.0f});
    platforms.push_back(Platform{2400, 350, 500, 120, 0.0f});

    // Floating platforms
    platforms.push_back(Platform{300, 450, 100, 20, 5.0f});
    platforms.push_back(Platform{500, 350, 100, 20, 5.0f});
    platforms.push_back(Platform{700, 250, 100, 20, 5.0f});

    // Collectibles
    collectibles.emplace_back(std::make_unique<GoldCollectible>(Vector2 {350, 400}));
    collectibles.emplace_back(std::make_unique<GoldCollectible>(Vector2 {550, 300}));
    collectibles.emplace_back(std::make_unique<GoldCollectible>(Vector2 {750, 200}));
    collectibles.emplace_back(std::make_unique<GoldCollectible>(Vector2 {1000, 500}));
    collectibles.emplace_back(std::make_unique<GoldCollectible>(Vector2 {1500, 450}));

    collectibles.emplace_back(std::make_unique<PotionCollectible>(Vector2 {450, 350}));
    collectibles.emplace_back(std::make_unique<PotionCollectible>(Vector2 {1200, 300}));        

      // Enemies
    enemies.emplace_back(Enemy{1000, 502, 100});
    enemies.emplace_back(Enemy{1600, 452, 100});

}

void Level1::Unload()
{
    Level::Unload();
    UnloadTexture(environmentTexture);  
}