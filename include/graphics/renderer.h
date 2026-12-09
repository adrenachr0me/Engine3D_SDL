#ifndef ENGINE3D_SDL_RENDERER_H
#define ENGINE3D_SDL_RENDERER_H

#include <glm/glm.hpp>
#include "graphics/color.h"
class Mesh;
class Renderer {
public:
    Renderer() = default;

    bool Init();
    void Shutdown();

    void SetClearColor(const Color& color) const;
    void Clear() const;
    void SetViewport(int width, int height) const;
    void SetProjection(const glm::mat4& projection) const;
    void Draw (const Mesh&) const;
    void SetModelMatrix(const glm::mat4& model) const;
    void SetViewMatrix(const glm::mat4& view) ;
private:
    bool initialized = false;
    glm::mat4 viewMatrix{1.0};
};

#endif // ENGINE3D_SDL_RENDERER_H
