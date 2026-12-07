#pragma once
#include "raylib.h"
#include "Animation.hpp"
#include "Bonus.hpp"

struct Collectible
{
    Vector2 position;
    bool collected = false;
    Color tint;
    Animation* animation;

    Collectible(Vector2 position);
    virtual ~Collectible();

    void Update(float deltaTime);
    void Draw(const Texture2D &texture) const;

    bool Hit(Rectangle other) const;

    virtual Bonus Collect() = 0;
};