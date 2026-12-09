#include "glad/glad.h"
#include "graphics/renderer.h"
#include <SDL3/SDL.h>
#include <glm/gtc/type_ptr.hpp>
#include "graphics/mesh.h"

bool Renderer::Init() {
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress))) {
        return false;
    }

    glEnable(GL_DEPTH_TEST);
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
}
void Renderer::SetViewMatrix(const glm::mat4& view){
    viewMatrix = view;
}

void Renderer::SetModelMatrix(const glm::mat4& model) const{
    if (!initialized) {
        return;
    }
    glm::mat4 modelView = viewMatrix * model;
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(modelView));
}
