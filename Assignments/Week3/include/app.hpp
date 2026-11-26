#pragma once
#include <string>
#include <unordered_map>
#include <memory>

#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "imgui.h"
#include <GLFW/glfw3.h>

#include "page.hpp"

class App
{
    private:
        GLFWwindow* m_window = nullptr;
        bool isInitialized = false;

        std::string m_title;    
        int m_width;
        int m_height;

    protected:
        std::shared_ptr<Page> m_currentPage = nullptr;
        std::unordered_map<std::string, std::shared_ptr<Page>> m_pages;

    public:
        App(int width, int height, const std::string& title);
        ~App() = default;

        bool Init();
        const std::string& GetTitle() const;
        int GetWidth() const;
        int GetHeight() const;

        void SetTitle(const std::string& title);
        void Run();
        void Cleanup();

        virtual std::string Render() = 0;  

        bool IsInitialized() const { return isInitialized; }

        void SetCurrentPage(std::shared_ptr<Page> page);

        void AddPage(std::shared_ptr<Page> page);
};