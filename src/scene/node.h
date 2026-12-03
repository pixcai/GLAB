#pragma once

#include "common.h"
#include "component.h"
#include "math/transform.h"

#include <memory>
#include <typeindex>
#include <unordered_map>

namespace glab::scene {

struct Node {
    Node();
    ~Node();

    NodeID id;
    NodeID parent;
    std::vector<NodeID> children;
    std::unordered_map<std::type_index, std::unique_ptr<Component>> components;

    math::Transform transform;

    template <typename T, typename... Args>
    void Add(Args&&... args) {
        components.try_emplace(typeid(T), std::make_unique<T>(std::forward<Args>(args)...));
    }

    template <typename T>
    void Remove() {
        components.erase(typeid(T));
    }

    template <typename T>
    T* Get() {
        if (auto it = components.find(typeid(T)); it != components.end()) {
            return static_cast<T*>(it->second.get());
        }
        return nullptr;
    }

    template <typename T>
    const T* Get() const {
        if (auto it = components.find(typeid(T)); it != components.end()) {
            return static_cast<T*>(it->second.get());
        }
        return nullptr;
    }
};

}  // namespace glab::scene
