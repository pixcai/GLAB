#include "core/id.h"
#include "geometry/geometry_helpers.h"
#include "rendering/material.h"
#include "rendering/mesh.h"
#include "rendering/shader.h"
#include "rendering/shader_manager.h"
#include "resource_factory.h"
#include "resource_manager.h"

namespace glab {

core::ResourceID ResourceFactory::CreateCube(float size) {
    auto [vertices, indices] = mesh::GeometryHelpers::MakeCube(size);
    return resource_manager.Add<mesh::Mesh>("builtin/cube", {std::move(vertices), std::move(indices)});
}

core::ResourceID ResourceFactory::CreateMaterial(rendering::ShaderType type) {
    return resource_manager.Add<rendering::Material>(
        "builtin/phong", {type, rendering::ShaderFeature::Lighting, glm::vec4{0.8f, 0.8f, 0.8f, 1.0f}, 0.5f, 0.5f});
}

}  // namespace glab
