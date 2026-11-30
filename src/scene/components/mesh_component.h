#pragma once

#include "core/id.h"

namespace glab::scene {

struct MeshComponent {
    core::ResourceID mesh_id;
    core::ResourceID material_id;
};

}  // namespace glab::scene
