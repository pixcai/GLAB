#pragma once

#include "core/id.h"

#include <glm/glm.hpp>

namespace glab::rendering {

struct RenderItem {
    core::ResourceID mesh_id;
    glm::mat4 world_matrix;
};

}  // namespace glab::rendering
