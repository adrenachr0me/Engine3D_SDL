//
// Created by telep on 12/9/2026.
//

#ifndef ENGINE3D_SDL__PLAYER_H
#define ENGINE3D_SDL__PLAYER_H
#include "scene/object_hierarchy.h"
#include "system/input.h"
#include "graphics/observer.h"
#include "scene/collision.h"
class Player : public TransformableObject, public UpdatableObject {
private:
    const Input& input;
    Observer& observer;
    const std::vector<AABB>* colliders = nullptr;
    glm::vec3 eyeOffset{0.0f, 1.7f, 0.0f};
    float moveSpeed = 5.0f;
    float mouseSensitivity = 0.1f;

public:
    Player(const Input& inputRef, Observer& observerRef, const glm::vec3& startPos = {0.0f, 0.0f, 3.0f});
    void SetColliders(const std::vector<AABB>* list) { colliders = list; }
    void Update(float deltaTime) override;
    bool CollidesWithAny() const;
    void SetMoveSpeed(float speed) { moveSpeed = speed; }
    void SetMouseSensitivity(float sens) { mouseSensitivity = sens; }
    void SetPosition(glm::vec3 newPos);
};
#endif //ENGINE3D_SDL__PLAYER_H