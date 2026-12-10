//
// Created by telep on 12/10/2026.
//

#ifndef ENGINE3D_SDL__MATERIAL_H
#define ENGINE3D_SDL__MATERIAL_H
#pragma once
#include <glm/glm.hpp>

struct Material {
    glm::vec4 ambient{0.2f, 0.2f, 0.2f, 1.0f};
    glm::vec4 diffuse{0.8f, 0.8f, 0.8f, 1.0f};
    glm::vec4 specular{1.0f, 1.0f, 1.0f, 1.0f};
    int shininess = 32;
};
#endif //ENGINE3D_SDL__MATERIAL_H