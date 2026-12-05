#pragma once

#include "rendering/material.h"
#include "rendering/mesh.h"
#include "scene/component.h"

namespace glab::scene {

struct MeshComponent : Component {
    rendering::MeshHandle mesh;
    rendering::MaterialHandle material;
};

}  // namespace glab::scene
