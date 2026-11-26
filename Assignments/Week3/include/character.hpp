#pragma once
#include <string>
#include <imgui.h>

struct Character
{
    char m_name[64];
    int m_strength;
    int m_agility;
    int m_intelligence;
    int m_vitality;
    std::string m_class;
    ImVec4 m_clan_color;

    Character()
        : m_strength(0), m_agility(0), m_intelligence(0), m_vitality(0), m_clan_color(ImVec4(1.0f, 1.0f, 1.0f, 1.0f)) , m_class("Sword blunter")
    {
        strcpy(m_name, "Lux\0");
    }
};