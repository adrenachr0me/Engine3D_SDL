//
// Created by telep on 12/10/2026.
//

#ifndef ENGINE3D_SDL__LIGHT_H
#define ENGINE3D_SDL__LIGHT_H
#pragma once
#include <glm/glm.hpp>

enum class LightType {
    Directional,
    Point,
    Spot
};

struct Light {
    bool enabled = true;
    LightType type = LightType::Point;

    glm::vec3 position{0.0f, 5.0f, 0.0f};
    glm::vec4 ambient{0.1f, 0.1f, 0.1f, 1.0f};
    glm::vec4 diffuse{0.8f, 0.8f, 0.8f, 1.0f};
    glm::vec4 specular{1.0f, 1.0f, 1.0f, 1.0f};

    float constantAttenuation = 1.0f;
    float linearAttenuation = 0.09f;
    float quadraticAttenuation = 0.032f;

    glm::vec3 spotDirection{0.0f, -1.0f, 0.0f};
    float spotCutoff = 30.0f;
    float spotExponent = 16.0f;
};
#endif //ENGINE3D_SDL__LIGHT_H