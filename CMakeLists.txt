cmake_minimum_required(VERSION 4.0)
project(Engine3D_SDL_)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.2.8
        GIT_SHALLOW TRUE
)

FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3 glm)

add_executable(${PROJECT_NAME}
        src/main.cpp
        external/glad/src/glad.c
        include/core/timer.h
        include/core/engine.h
        include/system/input.h
        src/core/engine.cpp
        src/core/timer.cpp
        src/system/input.cpp
        include/graphics/color.h
        include/graphics/renderer.h
        include/graphics/mesh.h
        src/graphics/renderer.cpp
        src/graphics/mesh.cpp
        src/graphics/primitive.cpp
        include/graphics/primitive.h
        src/graphics/observer.cpp
        include/graphics/observer.h
        include/scene/object_hierarchy.h
        src/scene/player.cpp
        include/scene/player.h
        src/scene/scene.cpp
        include/scene/scene.h
        src/graphics/light.cpp
        include/graphics/light.h
        src/graphics/material.cpp
        include/graphics/material.h
        src/graphics/bitmap_handler.cpp
        include/graphics/bitmap_handler.h
        src/graphics/obj_loader.cpp
        include/graphics/obj_loader.h
        include/scene/collision.h
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/external/glad/include
        ${CMAKE_SOURCE_DIR}/external/stb
)

find_package(OpenGL REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE
        SDL3::SDL3
        glm::glm
        OpenGL::GL
)
