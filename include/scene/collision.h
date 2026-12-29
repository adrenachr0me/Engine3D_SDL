#ifndef ENGINE3D_SDL__COLLISION_H
#define ENGINE3D_SDL__COLLISION_H
#include "glm/vec3.hpp"
#include "graphics/mesh.h"

struct AABB {
    glm::vec3 min{0.0f};
    glm::vec3 max{0.0f};
    bool enabled = true;
};
inline bool Intersects(const AABB& a, const AABB& b) {
    return (a.min.x <= b.max.x && a.max.x >= b.min.x) &&
           (a.min.y <= b.max.y && a.max.y >= b.min.y) &&
           (a.min.z <= b.max.z && a.max.z >= b.min.z);

}
inline AABB FromCenterSize(const glm::vec3& center, const glm::vec3& size) {
    glm::vec3 half = size * 0.5f;
    return { center - half, center + half };
}
inline AABB FromMesh (const Mesh& mesh, const glm::vec3& pos, const glm::vec3& scale = {1,1,1}) {
    const auto& positions = mesh.GetPositions();
    if (positions.empty()) {
        return {};
    }
    glm::vec3 minPt = positions[0];
    glm::vec3 maxPt = positions[0];
    for (const glm::vec3& p : positions) {
        minPt = glm::min(minPt, p);
        maxPt = glm::max(maxPt, p);
    }
    return {minPt * scale + pos, maxPt * scale + pos};
};
#endif //ENGINE3D_SDL__COLLISION_H