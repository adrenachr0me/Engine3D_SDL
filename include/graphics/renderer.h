#ifndef ENGINE3D_SDL_RENDERER_H
#define ENGINE3D_SDL_RENDERER_H

#include <glm/glm.hpp>

#include "material.h"
#include "light.h"
#include <vector>
#include "graphics/color.h"
class Mesh;
enum class ShadingMode {
    Flat,
    Smooth
};
class BitmapHandler;
class Renderer {
public:
    Renderer() = default;

    bool Init();
    void Shutdown();
    void SetLightingEnabled(bool enabled);
    void SetShadingMode(ShadingMode mode);
    void SetMaterial(const Material& mat);
    void ApplyLights(const std::vector<Light>& lights);
    void SetClearColor(const Color& color) const;
    void Clear() const;
    void SetViewport(int width, int height) const;
    void SetProjection(const glm::mat4& projection) const;
    void Draw (const Mesh&) const;
    void SetModelMatrix(const glm::mat4& model) const;
    void SetViewMatrix(const glm::mat4& view) ;
    bool IsLightingEnabled() const { return lightingEnabled; }
    void ToggleLighting() { SetLightingEnabled(!lightingEnabled); }
    ShadingMode GetShadingMode() const { return shadingMode; }
    void ToggleShadingMode() {
        SetShadingMode(shadingMode == ShadingMode::Smooth ? ShadingMode::Flat : ShadingMode::Smooth);
    }
    void BindTexture(const BitmapHandler* texture) const;
private:
    bool initialized = false;
    glm::mat4 viewMatrix{1.0};
    bool lightingEnabled = false;
    ShadingMode shadingMode = ShadingMode::Smooth;
};

#endif // ENGINE3D_SDL_RENDERER_H
