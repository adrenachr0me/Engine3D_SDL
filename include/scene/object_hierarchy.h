//
// Created by telep on 12/9/2026.
//

#ifndef ENGINE3D_SDL__OBJECT_HIERARCHY_H
#define ENGINE3D_SDL__OBJECT_HIERARCHY_H
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "graphics/renderer.h"
#include "graphics/mesh.h"
#include "graphics/bitmap_handler.h"
class GameObject {
public:
    virtual ~GameObject() = default;
};

class UpdatableObject : virtual public GameObject {
public:
    virtual void Update(float deltaTime) = 0;
};

class DrawableObject : virtual public GameObject {
public:
    virtual void Draw(Renderer& renderer) = 0;
};

class TransformableObject : virtual public GameObject {
protected:
    glm::vec3 position{0.0f, 0.0f, 0.0f};
    glm::vec3 rotation{0.0f, 0.0f, 0.0f};
    glm::vec3 scale{1.0f, 1.0f, 1.0f};

public:
    void SetPosition(const glm::vec3& pos) { position = pos; }
    void Translate(const glm::vec3& delta) { position += delta; }

    void SetRotation(const glm::vec3& rot) { rotation = rot; }
    void Rotate(const glm::vec3& delta) { rotation += delta; }

    void SetScale(const glm::vec3& s) { scale = s; }
    void Scale(const glm::vec3& factor) { scale *= factor; }

    const glm::vec3& GetPosition() const { return position; }
    const glm::vec3& GetRotation() const { return rotation; }
    const glm::vec3& GetScale() const { return scale; }

    glm::mat4 GetModelMatrix() const {
        glm::mat4 model(1.0f);
        model = glm::translate(model, position);
        model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, scale);
        return model;
    }
};

class MeshObject : public TransformableObject, public DrawableObject {
private:
    const Mesh* mesh{nullptr};
    Material mat;
public:
    explicit MeshObject(const Mesh* meshPtr) : mesh(meshPtr) {}

    void SetMesh(const Mesh* meshPtr) { mesh = meshPtr; }
    void SetMaterial(const Material& material) { mat = material; }
    void Draw(Renderer& renderer) override {
        if (!mesh) return;
        renderer.SetModelMatrix(GetModelMatrix());
        renderer.SetMaterial(mat);
        renderer.Draw(*mesh);
    }
};
class TexturedMeshObject : public MeshObject {
private:
    const BitmapHandler* texture = nullptr;
public:
explicit TexturedMeshObject(const Mesh* meshPtr, const BitmapHandler* texPtr = nullptr) : MeshObject(meshPtr), texture(texPtr) {}
    void SetTexture(const BitmapHandler* tex) {
        texture = tex;
    }
    void Draw(Renderer& renderer) override {
        renderer.BindTexture(texture);
        MeshObject::Draw(renderer);
        renderer.BindTexture(nullptr);
    }
};
class AnimatedMeshObject : public TexturedMeshObject, public UpdatableObject {
private:
    glm::vec3 angularVelocity{0.0f};
public:
    explicit AnimatedMeshObject(const Mesh* meshPtr, const glm::vec3& velocity = {0.0f, 0.0f, 0.0f}, const BitmapHandler* texPtr = nullptr)
    : TexturedMeshObject(meshPtr, texPtr), angularVelocity(velocity) {}
    void SetAngularVelocity(const glm::vec3& velocity) {
        angularVelocity = velocity;
    }
    const glm::vec3& GetAngularVelocity() const {
        return angularVelocity;
    }
    void Update(float deltaTime) override {
        Rotate(angularVelocity*deltaTime);
    }
};
#endif //ENGINE3D_SDL__OBJECT_HIERARCHY_H