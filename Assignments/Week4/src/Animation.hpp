#pragma once
#include "raylib.h"

struct Animation
{
    Rectangle firstFrame;
    int frameCount;

    int currentFrame;
    float frameTime;
    float timer;

    Animation(Rectangle firstFrame, int frameCount);
    Animation(float posX, float posY, float width, float height, int frameCount);
    void Update(float deltaTime);

    void Reset();
    bool IsFinished() const;

    Rectangle GetCurrentFrame() const;
};