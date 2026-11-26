#include "custom_app.hpp"
#include "character_info_base.hpp"
#include "character_info_advanced.hpp"
#include <iostream>

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 600;

void Save();

int main()
{
    CustomApp app(WINDOW_WIDTH, WINDOW_HEIGHT, "Week3 Assignment - A wonderful UI for character creation");
    if(!app.Init())
    {
        std::cerr << "Failed to initialize App" << std::endl;
        return -1;
    }

    // Add pages to the app
    app.AddPage(std::make_unique<CharacterInfoBase>());
    app.AddPage(std::make_unique<CharacterInfoAdvanced>()); 
    app.Run();

    app.Cleanup();

    return 0;
}

void Save()
{
    std::cout << "Save function called" << std::endl;
}