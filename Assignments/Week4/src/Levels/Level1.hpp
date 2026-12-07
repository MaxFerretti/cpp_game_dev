#pragma once

#include "Level.hpp"

struct Level1 : public Level
{
    Level1();
    ~Level1();

    void Load() override;
    void Unload() override;
};