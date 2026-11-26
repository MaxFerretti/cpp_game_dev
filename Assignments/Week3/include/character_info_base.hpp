#pragma once
#include "page.hpp"

struct CharacterInfoBase : public Page
{
    private:

        const int m_max_points = 12;
        const int m_max_attribute = 5;

    public: 
        CharacterInfoBase();
        virtual ~CharacterInfoBase() = default;

        std::string Render(Character* character) override;
};