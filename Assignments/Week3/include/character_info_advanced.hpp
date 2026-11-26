#pragma once
#include "page.hpp"
#include "character.hpp"

struct CharacterInfoAdvanced : public Page
{
    private:

        int m_class_index;
        const char* m_class_names[4] = {"Sword blunter", "Mana exhauster", "God annoyer", "Dominator of crackers"};

    public: 
        CharacterInfoAdvanced();
        virtual ~CharacterInfoAdvanced() = default;

        std::string Render(Character* character) override;
};