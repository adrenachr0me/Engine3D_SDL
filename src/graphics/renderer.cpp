#include "glad/glad.h"
#include "graphics/renderer.h"
#include <SDL3/SDL.h>
#include <glm/gtc/type_ptr.hpp>
#include "graphics/mesh.h"
#include "graphics/bitmap_handler.h"
bool Renderer::Init() {
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress))) {
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    initialized = true;
    return true;
}

void Renderer::Shutdown() {
    initialized = false;
}

void Renderer::SetClearColor(const Color& color) const {
    if (!initialized) {
        return;
    }
    glClearColor(color.r, color.g, color.b, color.a);
}

void Renderer::Clear() const {
    if (!initialized) {
        return;
    }
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void Renderer::SetLightingEnabled(bool enabled) {
    if (!initialized) {
        return;
    }
    lightingEnabled = enabled;
    if (enabled) {
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
    }
    else {
        glDisable(GL_LIGHTING);
    }

}

void Renderer::SetShadingMode(ShadingMode mode) {
    if (!initialized) {
        return;
    }
    shadingMode = mode;
    glShadeModel(mode == ShadingMode::Flat ? GL_FLAT : GL_SMOOTH);
}
void Renderer::SetMaterial(const Material &mat) {
    if (!initialized) {
        return;
    }
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(mat.ambient));
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(mat.diffuse));
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(mat.specular));
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, glm::clamp(mat.shininess, 1, 128));
}

void Renderer::ApplyLights(const std::vector<Light> &lights) {
    if (!initialized) {
        return;
    }
    for (size_t i = 0; i < std::min<size_t>(lights.size(), 8); i++) {
        const Light& light = lights[i];
        GLenum lightId = static_cast<GLenum>(GL_LIGHT0 + i);
        if (!light.enabled) {
            glDisable(lightId);
            continue;
        }
        else {
            glEnable(lightId);
            glLightfv(lightId, GL_AMBIENT, glm::value_ptr(light.ambient));
            glLightfv(lightId, GL_DIFFUSE, glm::value_ptr(light.diffuse));
            glLightfv(lightId, GL_SPECULAR, glm::value_ptr(light.specular));
            float w = (light.type == LightType::Directional) ? 0.0f : 1.0f;
            glm::vec4 pos(light.position, w);
            glLightfv(lightId, GL_POSITION, glm::value_ptr(pos));

            if (light.type == LightType::Directional) {
                glLightf(lightId, GL_CONSTANT_ATTENUATION, 1.0f);
                glLightf(lightId, GL_LINEAR_ATTENUATION, 0.0f);
                glLightf(lightId, GL_QUADRATIC_ATTENUATION, 0.0f);
                glLightf(lightId, GL_SPOT_CUTOFF, 180.0f);
            } else {
                glLightf(lightId, GL_CONSTANT_ATTENUATION, light.constantAttenuation);
                glLightf(lightId, GL_LINEAR_ATTENUATION, light.linearAttenuation);
                glLightf(lightId, GL_QUADRATIC_ATTENUATION, light.quadraticAttenuation);

                if (light.type == LightType::Spot) {
                    glLightfv(lightId, GL_SPOT_DIRECTION, glm::value_ptr(light.spotDirection));
                    glLightf(lightId, GL_SPOT_CUTOFF, light.spotCutoff);
                    glLightf(lightId, GL_SPOT_EXPONENT, light.spotExponent);
                } else {
                    glLightf(lightId, GL_SPOT_CUTOFF, 180.0f);
                }
            }
        }
    }
    for (size_t i = std::min<size_t>(lights.size(),8); i < 8; ++i) {
        glDisable(static_cast<GLenum>(GL_LIGHT0 + i));
    }
}



void Renderer::SetViewport(int width, int height) const {
    if (!initialized || width <= 0 || height <= 0) {
        return;
    }
    glViewport(0, 0, width, height);
}

void Renderer::SetProjection(const glm::mat4& projection) const {
    if (!initialized) {
        return;
    }
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projection));
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
static GLenum ToGLPrimitive(PrimitiveType type) {
    switch (type) {
        case PrimitiveType::Points: return GL_POINTS;
        case PrimitiveType::Lines: return GL_LINES;
        case PrimitiveType::LineStrip: return GL_LINE_STRIP;
        case PrimitiveType::LineLoop: return GL_LINE_LOOP;
        case PrimitiveType::Triangles: return GL_TRIANGLES;
        case PrimitiveType::TriangleStrip: return GL_TRIANGLE_STRIP;
        case PrimitiveType::TriangleFan: return GL_TRIANGLE_FAN;
        case PrimitiveType::Quads: return GL_QUADS;
    }
    return GL_TRIANGLES;
}
void Renderer::Draw (const Mesh& mesh) const{

    if (!initialized || !mesh.isValid()) {
        return;
    }
    GLenum mode = ToGLPrimitive(mesh.GetType());
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT,0, mesh.GetPositions().data());
    if (mesh.HasNormals()) {
        glEnableClientState(GL_NORMAL_ARRAY);
        glNormalPointer(GL_FLOAT,0, mesh.GetNormals().data());
    }
    if (mesh.HasColors()) {
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(3, GL_FLOAT, 0, mesh.GetColors().data());
    }
    else {glColor4f(1.0f, 1.0f, 1.0f, 1.0f);}
    if (mesh.HasTexCoords()) {
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glTexCoordPointer(2,GL_FLOAT, 0, mesh.GetTexCoords().data());
    }
    if (mesh.HasIndices()) {
        glDrawElements(mode, static_cast<GLsizei>(mesh.GetIndices().size()), GL_UNSIGNED_SHORT, mesh.GetIndices().data());
    }
    else {
        glDrawArrays(mode, 0, static_cast<GLsizei>(mesh.GetPositions().size()));
    }
    glDisableClientState(GL_VERTEX_ARRAY);
    if (mesh.HasNormals()) {
        glDisableClientState(GL_NORMAL_ARRAY);
    }
    if (mesh.HasColors()) {
        glDisableClientState(GL_COLOR_ARRAY);
    }
    if (mesh.HasTexCoords()) {
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    }
}
void Renderer::SetViewMatrix(const glm::mat4& view){
    if (!initialized) {
        return;
    }
    viewMatrix = view;
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(viewMatrix));
}

void Renderer::SetModelMatrix(const glm::mat4& model) const{
    if (!initialized) {
        return;
    }
    glm::mat4 modelView = viewMatrix * model;
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(modelView));
}
void Renderer::BindTexture(const BitmapHandler* texture) const{
    if (!initialized) return;
    if (texture != nullptr && texture->IsValid()) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture->GetId());

    }
    else {
        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
    }
}
