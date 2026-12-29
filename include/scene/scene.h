//
// Created by telep on 12/9/2026.
//

#ifndef ENGINE3D_SDL__SCENE_H
#define ENGINE3D_SDL__SCENE_H
#include <memory>
#include <vector>
#include "scene/object_hierarchy.h"
#include "graphics/light.h"
#include "collision.h"
class Scene {
private:
    std::vector<std::unique_ptr<GameObject>> objects;
    std::vector<UpdatableObject*> updatables;
    std::vector<DrawableObject*> drawables;
    std::vector<Light> lights;
    std::vector<AABB> colliders;
public:
    Scene() {
        lights.reserve(8);
    }
    template <typename T, typename... Args>
    T* EmplaceObject(Args&&... args) {
        static_assert(std::is_base_of_v<GameObject, T>, "T must inherit from GameObject");

        auto obj = std::make_unique<T>(std::forward<Args>(args)...);
        T* rawPtr = obj.get();

        if constexpr (std::is_base_of_v<UpdatableObject, T>) {
            updatables.push_back(rawPtr);
        }
        if constexpr (std::is_base_of_v<DrawableObject, T>) {
            drawables.push_back(rawPtr);
        }

        objects.push_back(std::move(obj));
        return rawPtr;
    }
    void Update(float dt) {
        for (auto* u : updatables) {
            u->Update(dt);
        }
    }

    void Draw(Renderer& renderer) const {
        for (auto* d : drawables) {
            d->Draw(renderer);
        }
    }
    void Clear() {
        updatables.clear();
        drawables.clear();
        objects.clear();
        lights.clear();
        colliders.clear();
    }
    Light& AddLight(const Light& light = {}) {
        if (lights.size() >= 8) {
            return lights.back();
        }
        return lights.emplace_back(light);
    }
    const std::vector<Light>& GetLights() const {
        return lights;
    }
    size_t AddCollider(const AABB& box) {
        colliders.push_back(box);
        return colliders.size() - 1;
    }
    const std::vector<AABB>& GetColliders() const {
        return colliders;
    }
    void SetColliderEnabled(size_t id, bool enabled) {
        if (id >= colliders.size()) {
            return;
        }
        colliders[id].enabled = enabled;
    }

};
#endif //ENGINE3D_SDL__SCENE_H