#include "page.hpp"

Page::Page(const std::string& title)
    : m_title(std::move(title)) 
{
}

const std::string& Page::GetTitle() const
{
    return m_title;
}

void Page::SetTitle(const std::string& title)
{
    m_title = std::move(title);
}

