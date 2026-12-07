cmake_minimum_required(VERSION 3.20)
project(Week4 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Sorgenti di raylib già presenti sul PC (compilati con lo stesso compilatore del progetto)
set(RAYLIB_SOURCE_DIR "C:/raylib/raylib" CACHE PATH "Cartella dei sorgenti di raylib")
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory("${RAYLIB_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/raylib" EXCLUDE_FROM_ALL)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS src/*.cpp)

add_executable(${PROJECT_NAME} ${SRC_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})