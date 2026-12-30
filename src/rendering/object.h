#pragma once

#include <string>
#include <variant>

#include "forward.h"
#include "math/transform.h"

namespace engine::rendering {

struct Object {
    ObjectID id;
    std::string name;
    std::variant<EmptyComponent> component;
    math::Transform transform;
};

}  // namespace engine::rendering
