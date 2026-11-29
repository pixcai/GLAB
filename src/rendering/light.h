#pragma once

#include <glm/glm.hpp>

namespace glab::rendering {

struct DirectionalLight {
    glm::vec3 color{1.0f, 1.0f, 1.0f};
    glm::vec3 direction{-0.5f, -1.0f, -0.5f};
};

}  // namespace glab::rendering
