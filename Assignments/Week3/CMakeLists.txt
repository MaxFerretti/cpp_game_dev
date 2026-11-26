cmake_minimum_required(VERSION 3.20)
project(UI_Dev LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_SCAN_FOR_MODULES ON)

set(glfw3_DIR "C:\\Program Files (x86)\\GLFW\\lib\\cmake\\glfw3")

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

add_subdirectory(third_party/imgui)

file(GLOB SRC_FILES CMAKE_CONFIGURE_DEPENDS src/*.cpp)

add_executable(${PROJECT_NAME} ${SRC_FILES})
target_link_libraries(${PROJECT_NAME} PRIVATE glfw OpenGL::GL imgui imgui_stdlib imgui_glfw imgui_opengl3 glfw)

target_include_directories(${PROJECT_NAME} PRIVATE include)
