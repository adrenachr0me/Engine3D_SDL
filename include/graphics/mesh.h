//
// Created by telep on 12/3/2026.
//

#ifndef ENGINE3D_SDL__MESH_H
#define ENGINE3D_SDL__MESH_H
#include <vector>
#include <glm/glm.hpp>
#include "graphics/color.h"
#include <cstdint>
enum class PrimitiveType {
    Points, Lines, LineStrip, LineLoop, Triangles, TriangleStrip, TriangleFan, Quads
};
class Mesh {
private:
    PrimitiveType type = PrimitiveType::Triangles;
    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec3> colors;
    std::vector<uint16_t> indices;
    std::vector<glm::vec2> texCoords;
public:
    Mesh() = default;
    PrimitiveType GetType() const;
    const std::vector<glm::vec3>& GetPositions() const;
    const std::vector<glm::vec3>& GetNormals() const;
    const std::vector<glm::vec3>& GetColors() const;
    const std::vector<uint16_t>& GetIndices() const;
    const std::vector<glm::vec2>& GetTexCoords() const;
    void SetType(PrimitiveType typ);
    void SetPositions(std::vector<glm::vec3> sugPos);
    void SetNormals(std::vector<glm::vec3> sugNor);
    void SetColors(std::vector<glm::vec3> sugCol);
    void SetIndices(std::vector<uint16_t> sugInd);
    void SetTexCoords(std::vector<glm::vec2> sugTex);
    bool isValid() const;
    bool HasIndices() const;
    bool HasNormals() const;
    bool HasColors() const;
    bool HasTexCoords() const;


};
#endif //ENGINE3D_SDL__MESH_H