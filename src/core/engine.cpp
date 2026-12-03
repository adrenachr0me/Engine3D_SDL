#include "core/engine.h"
#include <glm/gtc/matrix_transform.hpp>
#include "graphics/primitive.h"

Engine::~Engine() {
    Shutdown();
}

bool Engine::Init(const EngineConfig& cfg) {
    config = cfg;
    if (SDL_Init(SDL_INIT_VIDEO))
    {
        sdlInitialized = true;
    }
    else {
        return false;
    }

    if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3)) {
        Shutdown();
        return false;
    }
    if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3)) {
        Shutdown();
        return false;
    }
    if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_COMPATIBILITY)) {
        Shutdown();
        return false;
    }
    if (!SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24)) {
        Shutdown();
        return false;
    }
    if (!SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1)) {
        Shutdown();
        return false;
    }
    SDL_WindowFlags flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
    if (config.fullscreen == true) {
        flags |= SDL_WINDOW_FULLSCREEN;
    }
    window = SDL_CreateWindow(config.title.c_str(), config.width, config.height, flags);

    if (!window) {
        Shutdown();
        return false;
    }
    glContext = SDL_GL_CreateContext(window);
    if (!glContext) {
        Shutdown();
        return false;
    }
    if (!renderer.Init()) {
        Shutdown();
        return false;
    }
    if (config.vsync == true) {
        if (!SDL_GL_SetSwapInterval(-1)) {
            SDL_GL_SetSwapInterval(1);
        }
    }
    else {
        SDL_GL_SetSwapInterval(0);
    }

    timer.SetTargetFPS(config.targetFPS);
    SetClearColor(config.clearColor);
    UpdateViewportAndProjection();
    return true;
}

int Engine::GetWidth() const{
    return pixelWidth;
}
int Engine::GetHeight() const{
    return pixelHeight;
}
void Engine::SetClearColor(const Color& color) {
    config.clearColor = color;
    renderer.SetClearColor(color);
}
void Engine::SetFullscreen(bool mode) {
    if (window != nullptr && SDL_SetWindowFullscreen(window, mode)) {
        config.fullscreen = mode;
        UpdateViewportAndProjection();
    }
}
void Engine::UpdateViewportAndProjection() {
    if (!window) {
        return;
    }
    SDL_GetWindowSizeInPixels(window, &pixelWidth, &pixelHeight);
    if (pixelWidth <= 0 || pixelHeight <= 0) {
        return;
    }
    renderer.SetViewport(pixelWidth, pixelHeight);
    float aspect = static_cast<float>(pixelWidth) / static_cast<float>(pixelHeight);
    if (config.projectionType == ProjectionType::Perspective) {
        projectionMatrix = glm::perspective(glm::radians(config.fovDeg), aspect, config.nearPlane, config.farPlane);
    }
    if (config.projectionType == ProjectionType::Orthographic) {
        float halfW = config.orthoHalfHeight * aspect;
        projectionMatrix = glm::ortho(-halfW, halfW, -config.orthoHalfHeight, config.orthoHalfHeight, config.nearPlane, config.farPlane);
    }
    renderer.SetProjection(projectionMatrix);
}
void Engine::ProcessEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            isRunning = false;
        }
        else if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
            UpdateViewportAndProjection();
        }
        input.HandleEvent(event);
    }
}
void Engine::SetProjectionType(ProjectionType type) {
    if (config.projectionType == type) {
        return;
    }
    config.projectionType = type;
    UpdateViewportAndProjection();
}
void Engine::ToggleProjection() {
    if (config.projectionType == ProjectionType::Perspective) {
        SetProjectionType(ProjectionType::Orthographic);
    }
    else {
        SetProjectionType(ProjectionType::Perspective);
    }
}
void Engine::Run() {
    if (!window || !glContext){
        return;
    }
    isRunning = true;
    Mesh cube = Primitives::CreateCube(1.0f);
    float angle = 1.0f;
    while (isRunning) {
        timer.Tick();
        ProcessEvents();
        if (input.IsKeyPressed(SDL_SCANCODE_ESCAPE)) {
            isRunning = false;
        }
        if (input.IsKeyPressed(SDL_SCANCODE_F11)) {
            SetFullscreen(!config.fullscreen);
        }
        if (input.IsKeyPressed(SDL_SCANCODE_P)) {
            ToggleProjection();
        }
        renderer.Clear();
        angle += static_cast<float>(timer.GetDT());
        glm::mat4 model(1.0f);
        glm::mat4 transferedModel = glm::translate(model, glm::vec3(0.0f,0.0f, -4.0f));
        glm::mat4 rotatedModel = glm::rotate(transferedModel, angle, glm::vec3(1.0f,1.0f,0.0f));
        renderer.SetModelMatrix(rotatedModel);
        renderer.Draw(cube);
        SDL_GL_SwapWindow(window);
        input.EndFrame();
        if (!config.vsync) timer.LimitFPS();
    }
}
void Engine::Shutdown() {
    renderer.Shutdown();
    if (glContext) {
        SDL_GL_DestroyContext(glContext);
        glContext = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    if (sdlInitialized) {
        SDL_Quit();
        sdlInitialized = false;
    }
    isRunning = false;
}