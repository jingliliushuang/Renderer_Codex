cmake_minimum_required(VERSION 3.20)

project(BasicOpenGLRenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32)
    message(FATAL_ERROR "This sample uses the Win32/WGL OpenGL path and currently targets Windows.")
endif()

add_executable(Renderer WIN32
    src/main.cpp
    src/Camera.cpp
    src/Input.cpp
    src/Mesh.cpp
    src/OpenGL.cpp
    src/Renderer.cpp
    src/Scene.cpp
    src/Shader.cpp
    src/Window.cpp
)

target_include_directories(Renderer PRIVATE
    src
)

target_compile_definitions(Renderer PRIVATE
    UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

target_link_libraries(Renderer PRIVATE
    opengl32
    gdi32
    user32
)

if(MSVC)
    target_compile_options(Renderer PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(Renderer PRIVATE -Wall -Wextra -pedantic)
endif()
