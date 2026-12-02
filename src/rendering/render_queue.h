#pragma once

#include "material.h"
#include "mesh/mesh.h"
#include "rendering/light.h"

#include <vector>

#include <glm/glm.hpp>

namespace glab::rendering {

struct RenderCommand {
    mesh::MeshID mesh_id;
    MaterialID material_id;
    glm::mat4 world_matrix;
    DirectionalLight* light{nullptr};
};

struct RenderQueue {
    void Submit(RenderCommand command);
    void Sort();

    auto begin() const noexcept { return m_commands.begin(); }
    auto end() const noexcept { return m_commands.end(); }

private:
    std::vector<RenderCommand> m_commands;
};

}  // namespace glab::rendering
