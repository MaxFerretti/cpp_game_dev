#pragma once    
#include "Player.hpp"
#include "Level.hpp"
#include <unordered_map>
#include <memory>

enum class GameState
{
    Playing,
    Paused,
    GameOver,
    Victory
};

struct Game
{
    private:

    bool shouldClose = false;
    int currentLevelIndex = 0;
    int score;
    GameState state = GameState::Playing;

    std::unique_ptr<Player> player;
    Camera2D camera;

    std::unordered_map<int, std::unique_ptr<Level>> levels;
    Level* currentLevel;

    public:

    Game();
    ~Game();

    void Update(float deltaTime);
    void Draw() const;  

    bool ShouldClose() const;

    void ResetCamera();
    void ResetPlayer();

    void DrawUI() const;
};