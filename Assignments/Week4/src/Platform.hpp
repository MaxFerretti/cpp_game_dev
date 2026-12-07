#pragma once
#include <raylib.h>

struct Platform
{
    Rectangle rect;
    float obscillation_period;

    Platform(float x, float y, float width, float height, float obscillation_period = 0.0f);

    void Update(float deltaTime);
    void Draw(const Texture2D environmentTexture) const;
};

