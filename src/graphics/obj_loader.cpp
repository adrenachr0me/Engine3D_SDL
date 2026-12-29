
#include "graphics/obj_loader.h"

#include <sstream>

#include "graphics/primitive.h"

struct VertexRef {
    int pos = 0, uv = 0, norm = 0;
};
static int ResolveIndex(int raw, size_t size) {
    if (raw > 0) return raw - 1;
    if (raw < 0) return static_cast<int>(size) + raw;
    return -1;
}
Mesh ObjLoader::Load(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file) {
        std::cerr << "error";
        return {};
    }
    std::vector<glm::vec3> tempPos, tempNorm, outPos, outNorm;
    std::vector<glm::vec2> tempUV, outUV;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;
        if (prefix == "v") {
            glm::vec3 pos;
            iss >> pos.x >> pos.y >> pos.z;
            tempPos.push_back(pos);
        }
        else if (prefix == "vt") {
            glm::vec2 coord;
            iss >> coord.x >> coord.y;
            tempUV.push_back(coord);
        }
        else if (prefix == "vn") {
            glm::vec3 normals;
            iss >> normals.x >> normals.y >> normals.z;
            tempNorm.push_back(normals);
        }
        else if (prefix == "f") {
            std::vector<VertexRef> face;
            std::string token;
            while (iss >> token) {
                std::istringstream tokenStream(token);
                std::string part;
                int idx[3] = {0,0,0};
                int slot = 0;
                while (std::getline(tokenStream, part, '/') && slot < 3) {
                    if (!part.empty()) {
                        idx[slot] = std::stoi(part);
                    }
                    slot++;
                }
                face.push_back({idx[0], idx[1], idx[2]});

            }
            for (size_t i = 1; i + 1 < face.size(); ++i) {
                const VertexRef setup[3] = {face[0], face[i], face[i+1]};
                for (const VertexRef& ref : setup) {
                    int pIdx = ResolveIndex(ref.pos, tempPos.size());
                    if (pIdx < 0 || pIdx >= static_cast<int>(tempPos.size())) {
                        continue;
                    }
                    outPos.push_back(tempPos[pIdx]);

                    int uvIdx = ResolveIndex(ref.uv, tempUV.size());
                    if (uvIdx >= 0 && uvIdx < static_cast<int>(tempUV.size())) {
                        outUV.push_back(tempUV[uvIdx]);
                    }

                    int nIdx = ResolveIndex(ref.norm, tempNorm.size());
                    if (nIdx >= 0 && nIdx < static_cast<int>(tempNorm.size())) {
                        outNorm.push_back(tempNorm[nIdx]);
                    }
                }
            }
        }
    }
    if (outNorm.size() != outPos.size()) {
        outNorm.clear();
    }
    if (outUV.size() != outPos.size()) {
        outUV.clear();
    }
    return Primitives::Create(PrimitiveType::Triangles, std::move(outPos), {}, std::move(outNorm), {}, std::move(outUV));
}
