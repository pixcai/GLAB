#pragma once

#include <glm/glm.hpp>

namespace engine::math {

struct Transform {
    glm::mat4 world_matrix{1.0f};
};

}  // namespace engine::math
