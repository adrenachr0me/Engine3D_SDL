#include "graphics/observer.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

void Observer::SetPosition(const glm::vec3& pos) {
    this->position = pos;
};
Observer::Observer(const glm::vec3 &startPos, float startYaw, float startPitch) {
    position = startPos;
    yaw = startYaw;
    pitch = startPitch;
    UpdateVectors();
}
void Observer::UpdateVectors() {
    pitch = glm::clamp(pitch, -89.0f, 89.0f);
    glm::vec3 newFront;
    newFront.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    newFront.y = std::sin(glm::radians(pitch));
    newFront.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    front = glm::normalize(newFront);
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}
glm::mat4 Observer::GetViewMatrix() const {
    return glm::lookAt(position, position + front, up);
}
void Observer::Rotate(float deltaYaw, float deltaPitch) {
    yaw += deltaYaw;
    pitch += deltaPitch;

    if (pitch > 89.0f) {
        pitch = 89.0f;
    }
    if (pitch < -89.0f) {
        pitch = -89.0f;
    }

    UpdateVectors();
}

void Observer::SetPitch(float newPitch) {
    this->pitch = newPitch;
    UpdateVectors();
}
void Observer::SetYaw(float newYaw) {
    this->yaw = newYaw;
    UpdateVectors();
}



