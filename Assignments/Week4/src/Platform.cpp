#include "Platform.hpp"
#include <cmath>

Platform::Platform(float x, float y, float width, float height, float obscillation_period)
: rect{x, y, width, height}, obscillation_period{obscillation_period}
{
}

void Platform::Update(float deltaTime)
{
    if (obscillation_period > 0.0f)
    {
        rect.y += std::sinf(GetTime() * 2 * PI / obscillation_period);
    }
}

void Platform::Draw(const Texture2D environmentTexture) const
{
    Rectangle source = {0, 64, 32, 32}; 
    for (float x = rect.x; x < rect.x + rect.width; x += 32) 
    {
        for (float y = rect.y; y < rect.y + rect.height; y += 32)   
        {
            DrawTexturePro(environmentTexture, source, {x, y, 32, 32}, {0, 0}, 0, WHITE);
        }
    }
}