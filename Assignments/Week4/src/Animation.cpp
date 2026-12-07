#include "Animation.hpp"
#include "Config.hpp"

Animation::Animation(Rectangle firstFrame, int frameCount)
    : firstFrame(firstFrame), frameCount(frameCount), currentFrame(0), frameTime(1.0f), timer(0.0f)
{
}

Animation::Animation(float posX, float posY, float width, float height, int frameCount)
    : firstFrame({posX, posY, width, height}), frameCount(frameCount), currentFrame(0), frameTime(1.0f), timer(0.0f)
{
}

void Animation::Update(float deltaTime)
{
    timer += deltaTime * ANIMATION_SPEED;
    if (timer >= frameTime)
    {
        currentFrame = (currentFrame + 1) % frameCount;
        timer = 0.0f;
    }
}

void Animation::Reset()
{
    currentFrame = 0;
    timer = 0.0f;
}

bool Animation::IsFinished() const
{
    return currentFrame == frameCount - 1;
}

Rectangle Animation::GetCurrentFrame() const
{
    Rectangle frame = firstFrame;
    frame.x += currentFrame * firstFrame.width;

    return frame;
}