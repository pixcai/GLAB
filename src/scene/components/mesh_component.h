#pragma once

#include "mesh/mesh.h"
#include "rendering/material.h"
#include "resource_manager.h"

namespace glab::scene {

struct MeshComponent {
    mesh::MeshID mesh_id;
    rendering::MaterialID material_id;

    ~MeshComponent() {
        MeshManager::Destroy(mesh_id);
        MaterialManager::Destroy(material_id);
    }
};

}  // namespace glab::scene
