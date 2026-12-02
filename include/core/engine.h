//
// Created by telep on 12/2/2026.
//

#ifndef ENGINE3D_SDL__ENGINE_H
#define ENGINE3D_SDL__ENGINE_H
#include <string>

#include "SDL3/SDL.h"
#include "timer.h"
#include "glm/glm.hpp"
#include "system/input.h"
struct Color {
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 0.0f;
};
enum class ProjectionType {Perspective, Orthographic};
struct EngineConfig {
    std::string title = "3d engine";
    int width = 1280;
    int height = 720;
    bool fullscreen = false;
    bool vsync = false;
    int targetFPS = 60;
    float fovDeg = 60.0f;
    float orthoHalfHeight = 4.0f;
    Color clearColor{1.0f, 0.0f, 0.0f, 0.0f};
    float nearPlane = 0.1f;
    float farPlane = 100.0f;
    ProjectionType projectionType = ProjectionType::Perspective;
};
class Engine {
    SDL_Window* window = nullptr;
    SDL_GLContext glContext = nullptr;
    bool sdlInitialized = false;
    bool isRunning = false;
    EngineConfig config;
    int pixelWidth = 0;
    int pixelHeight = 0;
    glm::mat4 projectionMatrix{1.0f};
    Timer timer;
    Input input;



};
#endif //ENGINE3D_SDL__ENGINE_H