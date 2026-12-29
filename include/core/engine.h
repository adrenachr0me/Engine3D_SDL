//
// Created by telep on 12/2/2026.
//

#ifndef ENGINE3D_SDL__ENGINE_H
#define ENGINE3D_SDL__ENGINE_H
#include <string>

#include <SDL3/SDL.h>
#include <glm/glm.hpp>
#include "core/timer.h"
#include "graphics/color.h"
#include "graphics/renderer.h"
#include "system/input.h"
#include "graphics/observer.h"
#include "scene/player.h"
#include "scene/scene.h"
#include "graphics/obj_loader.h"
#include "scene/collision.h"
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
    Color clearColor{1.00f, 0.702f, 0.655f, 1.0f};
    float nearPlane = 0.1f;
    float farPlane = 100.0f;
    ProjectionType projectionType = ProjectionType::Perspective;
};
class Engine {
private:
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
    Observer observer;
    Scene scene;
    Renderer renderer;
    void ProcessEvents();
    void UpdateViewportAndProjection();
public:
    Engine() = default;
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    bool Init(const EngineConfig& = {});
    void Run();
    void Shutdown();
    void SetProjectionType(ProjectionType type);
    void ToggleProjection();
    void SetFullscreen(bool mode);
    int GetWidth() const;
    int GetHeight() const;
    void SetClearColor(const Color& color);
    ~Engine();


};
#endif //ENGINE3D_SDL__ENGINE_H