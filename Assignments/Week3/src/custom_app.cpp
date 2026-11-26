#include "custom_app.hpp"
#include <string>

CustomApp::CustomApp(int width, int height, const std::string& title)
    : App(width, height, std::move(title))
{
}
std::string CustomApp::Render()
{
    return m_currentPage->Render(&m_character);
}