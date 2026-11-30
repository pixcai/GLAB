#pragma once

#include "common.h"
#include "math/transform.h"

#include <any>
#include <typeindex>
#include <unordered_map>

namespace glab::scene {

struct Node {
    Node();
    ~Node();

    NodeID id;
    NodeID parent;
    std::vector<NodeID> children;
    std::unordered_map<std::type_index, std::any> components;

    math::Transform transform;

    template <typename Component>
    void Add(Component&& component) {
        components.insert_or_assign(typeid(Component), std::move(component));
    }

    template <typename Component>
    void Remove() {
        components.erase(typeid(Component));
    }

    template <typename Component>
    Component* Get() {
        if (auto it = components.find(typeid(Component)); it != components.end()) {
            return &std::any_cast<Component&>(it->second);
        }
        return nullptr;
    }

    template <typename Component>
    const Component* Get() const {
        if (auto it = components.find(typeid(Component)); it != components.end()) {
            return &std::any_cast<Component&>(it->second);
        }
        return nullptr;
    }
};

}  // namespace glab::scene
