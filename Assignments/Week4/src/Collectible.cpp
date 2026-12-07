#include "Collectible.hpp"
#include "raylib.h"

Collectible::Collectible(Vector2 position) : position(position), collected(false)
{
}

Collectible::~Collectible()
{
}

void Collectible::Update(float deltaTime)
{
    if (animation)
        animation->Update(deltaTime);
}

void Collectible::Draw(const Texture2D &texture) const
{
    if (!animation)
        return;

    if (!collected)
    {
        Rectangle frame = animation->GetCurrentFrame();
        Vector2 origin = {0, 0};
        Rectangle dest = {position.x, position.y, frame.width, frame.height};

        DrawTexturePro(texture, frame, dest, origin, 0.0f, tint);
    }
}

bool Collectible::Hit(Rectangle other) const
{
    return !collected && CheckCollisionRecs({position.x, position.y, animation->GetCurrentFrame().width, animation->GetCurrentFrame().height}, other);
}