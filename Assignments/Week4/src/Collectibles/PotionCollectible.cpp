#include "PotionCollectible.hpp"

PotionCollectible::PotionCollectible(Vector2 position)
: Collectible(position)
{
    animation = new Animation(0, 200, 16, 16, 8);
    tint = GREEN;
}

Bonus PotionCollectible::Collect()
{
    collected = true;
    Bonus bonus;
    bonus.scoreBonus = 0;
    bonus.healthBonus = 10;

    return bonus;
}