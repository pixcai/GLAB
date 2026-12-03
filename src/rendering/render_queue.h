#pragma once

#include "light.h"
#include "material.h"
#include "mesh.h"

#include <vector>

#include <glm/glm.hpp>

namespace glab::rendering {

struct RenderCommand {
    MeshID mesh_id;
    MaterialID material_id;
    glm::mat4 world_matrix;
    DirectionalLight* light{nullptr};
};

struct RenderQueue {
    void Submit(RenderCommand command);
    void Sort();
    void Clear() { m_commands.clear(); }

    auto begin() const noexcept { return m_commands.begin(); }
    auto end() const noexcept { return m_commands.end(); }

private:
    std::vector<RenderCommand> m_commands;
};

}  // namespace glab::rendering
