#include "graphics/primitive.h"
#include <utility>
#
namespace Primitives {
    Mesh Create(PrimitiveType type,
                std::vector<glm::vec3> positions,
                std::vector<glm::vec3> colors,
                std::vector<glm::vec3> normals,
                std::vector<uint16_t> indices) {
        Mesh mesh;
        mesh.SetType(type);
        mesh.SetPositions(std::move(positions));
        if (!colors.empty()) {
            mesh.SetColors(std::move(colors));
        }
        if (!normals.empty()) {
            mesh.SetNormals(std::move(normals));
        }
        if (!indices.empty()) {
            mesh.SetIndices(std::move(indices));
        }
        return mesh;
    }
    Mesh CreateTriangle (float size) {
        float h = size * 0.5f;
        std::vector<glm::vec3> positions = {
            {-h, -h, 0.0f},
            { h, -h, 0.0f},
            { 0.0f,  h, 0.0f}
        };
        glm::vec3 normal = glm::normalize(
            glm::cross(positions[1] - positions[0], positions[2] - positions[0])
        );
        std::vector<glm::vec3> normals(3, normal);
        std::vector<glm::vec3> colors = {
            { 1.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f }
        };
        return Create(PrimitiveType::Triangles, std::move(positions), std::move(colors), std::move(normals));
    }
    Mesh CreateQuad(float w, float h) {
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        std::vector<glm::vec3> positions = {
            {-hw, -hh, 0.0f},
            {hw, -hh, 0.0f},
            {hw, hh, 0.0f},
            {-hw, hh, 0.0f}
        };
        glm::vec3 normal = glm::normalize(glm::cross(positions[1] - positions[0], positions[2] - positions[0]));
        std::vector<glm::vec3> normals(4, normal);
        std::vector<glm::vec3> colors = {
            { 1.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
            { 0.0f, 0.0f, 1.0f },
            { 0.0f, 0.0f, 0.0f }
        };
        return Create(PrimitiveType::Quads, std::move(positions), std::move(colors), std::move(normals));
    }
    Mesh CreateCube(float size) {
        float h = size * 0.5f;
        std::vector<glm::vec3> positions;
        std::vector<glm::vec3> normals;
        std::vector<glm::vec3> colors;
        std::vector<uint16_t> indices;
        auto addFace = [&](const glm::vec3& p0,
                       const glm::vec3& p1,
                       const glm::vec3& p2,
                       const glm::vec3& p3,
                       const glm::vec3& color) {
            uint16_t base = static_cast<uint16_t>(positions.size());
            positions.push_back(p0);
            positions.push_back(p1);
            positions.push_back(p2);
            positions.push_back(p3);
            glm::vec3 n = glm::normalize(glm::cross(p1 - p0, p2 - p0));
            normals.push_back(n);
            normals.push_back(n);
            normals.push_back(n);
            normals.push_back(n);
            colors.push_back(color);
            colors.push_back(color);
            colors.push_back(color);
            colors.push_back(color);
            indices.push_back(base);
            indices.push_back(static_cast<uint16_t>(base+1));
            indices.push_back(static_cast<uint16_t>(base+2));
            indices.push_back(base);
            indices.push_back(static_cast<uint16_t>(base+2));
            indices.push_back(static_cast<uint16_t>(base+3));
        };
        addFace({-h,-h, h}, { h,-h, h}, { h, h, h}, {-h, h, h}, {0.9f, 0.3f, 0.3f});
        addFace({ h,-h,-h}, {-h,-h,-h}, {-h, h,-h}, { h, h,-h}, {0.3f, 0.8f, 0.4f});
        addFace({ h,-h, h}, { h,-h,-h}, { h, h,-h}, { h, h, h}, {0.3f, 0.5f, 0.9f});
        addFace({ -h,-h, -h}, { -h,-h,h}, { -h, h,h}, { -h, h, -h}, {0.95f, 0.8f, 0.2f});
        addFace({ -h,h, h}, { h,h,h}, { h, h,-h}, { -h, h, -h}, {0.2f, 0.85f, 0.85f});
        addFace({-h, -h, -h}, {h, -h, -h}, {h, -h, h}, {-h, -h, h}, {0.85f, 0.35f, 0.85f});

        return Create(PrimitiveType::Triangles, std::move(positions), std::move(colors), std::move(normals), std::move(indices));
    }
    Mesh CreateSphere(float radius, int slices, int stacks, glm::vec3& color) {
        const float PI = 3.1415f;
        std::vector<glm::vec3> positions;
        std::vector<glm::vec3> normals;
        std::vector<glm::vec3> colors;
        std::vector<uint16_t> indices;
        for (int i = 0; i <= stacks; ++i) {
            float phi = -PI * 0.5f + (static_cast<float>(i) / static_cast<float>(stacks)) * PI;
            float y = radius * std::sin(phi);
            float r = radius * std::cos(phi);

            for (int j = 0; j <= slices; ++j) {
                float theta = (static_cast<float>(j) / static_cast<float>(slices)) * 2.0f * PI;
                float x = r * std::cos(theta);
                float z = r * std::sin(theta);

                glm::vec3 pos{x, y, z};
                positions.push_back(pos);
                normals.push_back(glm::normalize(pos));
                colors.push_back(color);
            }
        }
        int stride = slices + 1;
        for (int i = 0; i < stacks; ++i) {
            for (int j = 0; j < slices; ++j) {
                uint16_t k1 = static_cast<uint16_t>(i * stride + j);
                uint16_t k2 = static_cast<uint16_t>((i + 1) * stride + j);

                indices.push_back(k1);
                indices.push_back(static_cast<uint16_t>(k2 + 1));
                indices.push_back(static_cast<uint16_t>(k1 + 1));

                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(static_cast<uint16_t>(k2 + 1));
            }
        }
        return Create(PrimitiveType::Triangles, std::move(positions), std::move(colors), std::move(normals), std::move(indices));
    }
}
