//
// Created by telep on 12/9/2026.
//

#ifndef ENGINE3D_SDL__OBSERVER_H
#define ENGINE3D_SDL__OBSERVER_H
#include <glm/glm.hpp>
#include <glm/glm.hpp>

class Observer {
private:
    glm::vec3 position{0.0f, 0.0f, 3.0f};
    glm::vec3 front{0.0f, 0.0f, -1.0f};
    glm::vec3 up{0.0f, 1.0f, 0.0f};
    glm::vec3 right{1.0f, 0.0f, 0.0f};
    glm::vec3 worldUp{0.0f, 1.0f, 0.0f};

    float yaw = -90.0f;
    float pitch = 0.0f;

    void UpdateVectors();

public:
    Observer() = default;
    Observer(const glm::vec3& startPos, float startYaw = -90.0f, float startPitch = 0.0f);

    void SetPosition(const glm::vec3& pos);
    void SetYaw(float newYaw);
    void SetPitch(float newPitch);
    void Rotate(float deltaYaw, float deltaPitch);

    const glm::vec3& GetPosition() const { return position; }
    const glm::vec3& GetFront() const { return front; }
    const glm::vec3& GetRight() const { return right; }
    const glm::vec3& GetUp() const { return up; }
    const glm::vec3& GetWorldUp() const { return worldUp; }
    float GetYaw() const { return yaw; }
    float GetPitch() const { return pitch; }

    glm::mat4 GetViewMatrix() const;
};
#endif //ENGINE3D_SDL__OBSERVER_H