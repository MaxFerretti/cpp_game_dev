#include "GoldCollectible.hpp"

GoldCollectible::GoldCollectible(Vector2 position) 
: Collectible(position)
{
    animation = new Animation(0, 200, 16, 16, 8);
    tint = WHITE;
}

Bonus GoldCollectible::Collect()
{
    collected = true;
    Bonus bonus;
    bonus.scoreBonus = 10;
    bonus.healthBonus = 0;

    return bonus;
}