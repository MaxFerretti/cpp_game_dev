#pragma once

#include "Collectible.hpp"

struct PotionCollectible : public Collectible
{
    PotionCollectible(Vector2 position);

    Bonus Collect() override;
};