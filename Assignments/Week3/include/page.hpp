#pragma once
#include <string>
#include "character.hpp"

struct Page
{
    private:
        std::string m_title;

    public:
        Page(const std::string& title);
        virtual ~Page() = default;

        virtual std::string Render(Character* character) = 0;
        const std::string& GetTitle() const;
        void SetTitle(const std::string& title);

};