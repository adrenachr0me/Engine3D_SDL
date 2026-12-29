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
    renderer.SetLightingEnabled(true);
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

    BitmapHandler floorTex;
    BitmapHandler sphereTex;
    BitmapHandler houseTex;
    houseTex.LoadFromFile("../assets/WoodHouse.jpg", false, true);
    Mesh House = ObjLoader::Load("../assets/WoodHouse.obj");
    sphereTex.LoadFromFile("../assets/floral_jacquard_diff_1k.jpg", true, true);
    Light& flashlight = scene.AddLight();
    flashlight.type = LightType::Spot;
    flashlight.spotCutoff = 15.0f;
    Light& sun = scene.AddLight();
    sun.type = LightType::Directional;
    sun.position = glm::vec3{-3.5f, 6.0f, 0.4f};
    sun.specular = glm::vec4{0.0f, 0.0f, 0.0f, 1.0f};
    flashlight.enabled = false;
    sun.diffuse = {0.65f, 0.25f, 0.3f, 1.0f};
    floorTex.LoadFromFile("../assets/asphalt_snow_diff_1k.jpg", true, true);
    Mesh sphereMesh = Primitives::CreateSphere(1.5f, 48, 72, {0.3f, 0.5f, 0.9f});
    Mesh cubeMesh = Primitives::CreateCube(1.0f);
    Mesh floorMesh = Primitives::CreateGrid(200.0f, 200.0f, 100, 100, 50.0f, 50.0f);
    floorMesh.SetColors({});
    Mesh triangle = Primitives::CreateTriangle(3.0f);
    Mesh RwallMesh = Primitives::CreateGrid(20.0f, 7.0f, 40, 8, 5.0f, 1.0f);
    auto* player = scene.EmplaceObject<Player>(input, observer, glm::vec3{0.0f, 0.0f, 4.0f});
    auto* sphere = scene.EmplaceObject<AnimatedMeshObject>(&sphereMesh, glm::vec3 {60.0f, 155.0f, 0.0f}, &sphereTex);
    sphere->SetPosition({6.0f, 1.0f, -2.0f});
    auto* floor = scene.EmplaceObject<TexturedMeshObject>(&floorMesh, &floorTex);
    auto* rWall = scene.EmplaceObject<TexturedMeshObject>(&RwallMesh, &floorTex);
    auto* house = scene.EmplaceObject<TexturedMeshObject>(&House, &houseTex);
    house->SetPosition({10.0f, -1.5f, 12.0f});
    house->SetScale({6.0f,6.0f,6.0f});
    floor->SetPosition({0.0f, -1.5f, 0.0f});
    floor->SetRotation({-90.0f, 0.0f, 0.0f});
    rWall->SetPosition({8.0f, 2.0f, 0.0f});
    rWall->SetRotation({0.0f, -90.0f,0.0f});

    Material matteFloor;
    matteFloor.specular = {0.0f, 0.0f, 0.0f, 1.0f};
    matteFloor.shininess = 1;
    floor->SetMaterial(matteFloor);

    auto* centerCube = scene.EmplaceObject<AnimatedMeshObject>(&cubeMesh, glm::vec3{0.0f, 60.0f, 0.0f});
    centerCube->SetPosition({0.0f, 0.0f, -3.0f});
    auto* trinity = scene.EmplaceObject<MeshObject>(&triangle);
    trinity->SetPosition({-5.0f, 2.0f, -4.0f});
    auto* leftCube = scene.EmplaceObject<AnimatedMeshObject>(&cubeMesh, glm::vec3{45.0f, 0.0f, 30.0f});
    leftCube->SetPosition({-2.5f, 0.5f, -5.0f});
    leftCube->SetScale({1.5f, 1.5f, 1.5f});
    SDL_SetWindowRelativeMouseMode(window, true);

    scene.AddCollider(FromCenterSize({8.0f, 2.0f, 0.0f}, {0.2f, 7.0f, 20.0f}));
    scene.AddCollider(FromMesh(cubeMesh, leftCube->GetPosition(), leftCube->GetScale()));
    player->SetColliders(&scene.GetColliders());
    while (isRunning) {
        ProcessEvents();
        timer.Tick();
        if (input.IsKeyPressed(SDL_SCANCODE_ESCAPE)) {
            isRunning = false;
        }
        if (input.IsKeyPressed(SDL_SCANCODE_F11)) {
            SetFullscreen(!config.fullscreen);
        }
        if (input.IsKeyPressed(SDL_SCANCODE_F1)) {
            renderer.ToggleLighting();
        }
        if (input.IsKeyPressed(SDL_SCANCODE_F2)) {
            renderer.ToggleShadingMode();
        }
        if (input.IsKeyPressed(SDL_SCANCODE_P)) {
            ToggleProjection();
        }
        if (input.IsKeyPressed(SDL_SCANCODE_F)) {
            flashlight.enabled = !flashlight.enabled;
        }
        float dt = static_cast<float>(timer.GetDT());
        scene.Update(dt);
        float floorTop = floor->GetPosition().y;
        if (player->GetPosition().y < floorTop) {
            glm::vec3 defPos = player->GetPosition();
            defPos.y = floorTop;
            player->SetPosition(defPos);
        }
        renderer.Clear();
        renderer.SetViewMatrix(observer.GetViewMatrix());
        flashlight.position = observer.GetPosition();
        flashlight.spotDirection = observer.GetFront();
        renderer.ApplyLights(scene.GetLights());
        scene.Draw(renderer);
        SDL_GL_SwapWindow(window);
        input.EndFrame();
        if (!config.vsync) timer.LimitFPS();
    }
    scene.Clear();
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