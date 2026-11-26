#pragma once

#include "app.hpp"
#include "character.hpp"

class CustomApp : public App
{
    private:
        Character m_character;

    public:
        CustomApp(int width, int height, const std::string& title);
        virtual ~CustomApp() = default;

        virtual std::string Render() override;
};
