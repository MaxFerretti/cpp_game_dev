#include "app.hpp"

#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "imgui.h"
#include <GLFW/glfw3.h>

App::App(int width, int height, const std::string& title)
    : m_width(width), m_height(height), m_title(title)
{
}

bool App::Init()
{
    if(!glfwInit())
    {
        return false;
    }
    
    m_window = glfwCreateWindow(m_width, m_height, "Week3 Assignment - A wonderful UI", nullptr, nullptr);
    if (!m_window)
    {
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1); // Enable vsync

    // imgui setup
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO(); 

    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    isInitialized = true;
    return true;
}

void App::Run()
{
    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Set to full window size
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;

        // Render current page
        if (m_currentPage)
        {
            ImGui::Begin(m_currentPage->GetTitle().c_str());

            // Render the current page
            std::string next_page = Render();

            // Check if the current page requested a navigation to another page
            if (!next_page.empty() && m_pages.find(next_page) != m_pages.end())
            {
                m_currentPage = m_pages[next_page];
            }

            ImGui::End();
        }

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(m_window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(m_window);
    }
}



void App::SetCurrentPage(std::shared_ptr<Page> page)
{
    m_currentPage = page;
}

void App::AddPage(std::shared_ptr<Page> page)
{
    m_pages.insert({page->GetTitle(), std::move(page)});

    if (!m_currentPage)
        m_currentPage = m_pages.begin()->second;
}

const std::string& App::GetTitle() const
{
    return m_title;
}

int App::GetWidth() const
{
    return m_width;
}

int App::GetHeight() const
{
    return m_height;
}

void App::SetTitle(const std::string& title)
{
    m_title = std::move(title);
}

void App::Cleanup()
{
   
    if(isInitialized && m_window != nullptr)
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }
}