#pragma once

#include "Collectible.hpp"

struct GoldCollectible : public Collectible
{
    GoldCollectible(Vector2 position);

    Bonus Collect() override;
};