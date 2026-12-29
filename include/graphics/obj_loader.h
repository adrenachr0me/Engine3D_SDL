//
// Created by telep on 12/26/2026.
//

#ifndef ENGINE3D_SDL__OBJ_LOADER_H
#define ENGINE3D_SDL__OBJ_LOADER_H
#include "graphics/mesh.h"
#include <string>
#include <fstream>
#include <iostream>
namespace ObjLoader {
    Mesh Load(const std::string &filepath);
}
#endif //ENGINE3D_SDL__OBJ_LOADER_H