//
// Created by telep on 12/9/2026.
//

#include "scene/player.h"
#include "scene/object_hierarchy.h"
#include "graphics/observer.h"
#include "system/input.h"
Player::Player(const Input &inputRef, Observer &observerRef, const glm::vec3 &startPos) : input(inputRef), observer(observerRef){
    position = startPos;
    observer.SetPosition(position+eyeOffset);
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
        Translate(glm::normalize(moveDir) * currentSpeed * deltaTime);
    }
    observer.SetPosition(position + eyeOffset);
}
void Player::SetPosition(glm::vec3 newPos) {
    position = newPos;
    observer.SetPosition(position+eyeOffset);
}
