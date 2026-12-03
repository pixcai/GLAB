#pragma once

#include "resource_manager.h"
#include "scene/component.h"

namespace glab::scene {

struct MeshComponent : Component {
    MeshComponent() = default;
    MeshComponent(MeshHandle&& mesh, MaterialHandle&& material)
        : mesh(std::move(mesh)), material(std::move(material)) {}

    MeshHandle mesh;
    MaterialHandle material;
};

}  // namespace glab::scene
