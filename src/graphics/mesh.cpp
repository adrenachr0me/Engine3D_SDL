#include "graphics/mesh.h"
#include <utility>

PrimitiveType Mesh::GetType() const {
    return type;
}

const std::vector<glm::vec3>& Mesh::GetPositions() const {
    return positions;
}
const std::vector<glm::vec3>& Mesh::GetNormals() const {
    return normals;
}
const std::vector<glm::vec3>& Mesh::GetColors() const {
    return colors;
}
const std::vector<uint16_t>& Mesh::GetIndices() const {
    return indices;
}
const std::vector<glm::vec2>& Mesh::GetTexCoords() const{
    return texCoords;
}


void Mesh::SetType(PrimitiveType typ) {
    type = typ;
}

void Mesh::SetPositions(std::vector<glm::vec3> sugPos) {
    positions = std::move(sugPos);
}
void Mesh::SetNormals(std::vector<glm::vec3> sugNor) {
    normals = std::move(sugNor);
}
void Mesh::SetColors(std::vector<glm::vec3> sugCol) {
    colors = std::move(sugCol);
}
void Mesh::SetIndices(std::vector<uint16_t> sugInd) {
    indices = std::move(sugInd);
}
void Mesh::SetTexCoords(std::vector<glm::vec2> sugTex) {
    texCoords = std::move(sugTex);
}


bool Mesh::isValid() const {
    if (positions.empty()) {
        return false;
    }
    if (HasNormals() && normals.size() != positions.size()) {
        return false;
    }
     if (HasColors() && colors.size() != positions.size()) {
        return false;
    }
    if (HasTexCoords() && texCoords.size() != positions.size()) return false;
    return true;
}
bool Mesh::HasIndices() const {
    if (!indices.empty()) {
        return true;
    }
    return false;
}
bool Mesh::HasNormals() const {
    if (!normals.empty()) {
        return true;
    }
    return false;
}
bool Mesh::HasColors() const {
    if (!colors.empty()) {
        return true;
    }
    return false;
}
bool Mesh::HasTexCoords() const {
    if (!texCoords.empty()) {
        return true;
    }
    return false;
}
