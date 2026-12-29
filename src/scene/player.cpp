//
// Created by telep on 12/9/2026.
//

#include "scene/player.h"
#include "scene/object_hierarchy.h"
#include "graphics/observer.h"
#include "system/input.h"
#include "scene/collision.h"
Player::Player(const Input &inputRef, Observer &observerRef, const glm::vec3 &startPos) : input(inputRef), observer(observerRef){
    position = startPos;
    observer.SetPosition(position+eyeOffset);
}
bool Player::CollidesWithAny() const {
    if (!colliders) {
        return false;
    }
    AABB playerBox{
        {position.x - 0.3f, position.y, position.z - 0.3f},
        {position.x + 0.3f, position.y + 1.8f, position.z + 0.3f},
        true
    };
    for (const AABB& box : *colliders) {
        if (box.enabled && Intersects(playerBox, box)) {
            return true;
        }
    }
    return false;

}

void Player::Update(float deltaTime) {
    float currentSpeed = moveSpeed;
    float dx = 0.0f;
    float dy = 0.0f;
    input.GetMouseDelta(dx, dy);

    if (dx != 0.0f || dy != 0.0f) {
        observer.Rotate(dx * mouseSensitivity, -dy * mouseSensitivity);
    }
    glm::vec3 forward = observer.GetFront();
    forward.y = 0.0f;
    if (glm::length(forward) > 0.0f) {
        forward = glm::normalize(forward);
    }
    glm::vec3 right = observer.GetRight();
    glm::vec3 up = observer.GetWorldUp();
    glm::vec3 moveDir(0.0f);
    if (input.IsKeyDown(SDL_SCANCODE_W)) moveDir += forward;
    if (input.IsKeyDown(SDL_SCANCODE_S)) moveDir -= forward;
    if (input.IsKeyDown(SDL_SCANCODE_D)) moveDir += right;
    if (input.IsKeyDown(SDL_SCANCODE_A)) moveDir -= right;
    if (input.IsKeyDown(SDL_SCANCODE_SPACE)) moveDir += up;
    if (input.IsKeyDown(SDL_SCANCODE_LCTRL)) moveDir -= up;
    if (input.IsKeyDown(SDL_SCANCODE_LSHIFT)) currentSpeed *= 1.5f;
    if (glm::length(moveDir) > 0.0f) {
        glm::vec3 delta = glm::normalize(moveDir) * currentSpeed * deltaTime;
        position.x += delta.x;
        if (CollidesWithAny()) {
            position.x -= delta.x;
        }
        position.y += delta.y;
        if (CollidesWithAny()) {
            position.y -= delta.y;
        }
        position.z += delta.z;
        if (CollidesWithAny()) {
            position.z -= delta.z;
        }
    }
    observer.SetPosition(position + eyeOffset);
}
void Player::SetPosition(glm::vec3 newPos) {
    position = newPos;
    observer.SetPosition(position+eyeOffset);
}
