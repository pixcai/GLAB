#pragma once

#include "mesh/mesh.h"
#include "rendering/material.h"
#include "rendering/shader.h"

namespace glab {

struct ResourceFactory {
    static mesh::MeshID CreateCube(float size);
    static rendering::MaterialID CreateMaterial(rendering::ShaderType type);
};

}  // namespace glab
