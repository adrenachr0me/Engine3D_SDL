//
// Created by telep on 12/3/2026.
//

#ifndef ENGINE3D_SDL__PRIMITIVE_H
#define ENGINE3D_SDL__PRIMITIVE_H
#include "graphics/mesh.h"
namespace Primitives {
    Mesh Create(PrimitiveType type,
    std::vector<glm::vec3> positions,
    std::vector<glm::vec3> colors = {},
    std::vector<glm::vec3> normals = {},
    std::vector<uint16_t> indices = {},
    std::vector<glm::vec2> texCoords = {});
    Mesh CreateTriangle(float size = 1.0f);
    Mesh CreateQuad(float w = 1.0f, float h = 1.0f);
    Mesh CreateCube(float size = 1.0f, float uvScale = 1.0f);
    Mesh CreateSphere(float radius, int slices, int stacks, const glm::vec3& color);
    Mesh CreateGrid(float width, float height, int segX, int segY, float uvScaleX = 1.0f, float uvScaleY = 1.0f);
}
#endif //ENGINE3D_SDL__PRIMITIVE_H