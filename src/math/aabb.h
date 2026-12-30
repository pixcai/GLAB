#pragma once

#include <glm/glm.hpp>

namespace engine::math {

struct AABB {
    glm::vec3 min{0.0f};
    glm::vec3 max{0.0f};
};

}  // namespace engine::math
