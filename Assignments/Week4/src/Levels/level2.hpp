#pragma once

#include "Level.hpp"

struct Level2 : public Level
{
    Level2();
    ~Level2();

    void Load() override;
    void Unload() override;
};