#pragma once

#include "core/id.h"
#include "rendering/light.h"

#include <vector>

#include <glm/glm.hpp>

namespace glab::rendering {

struct RenderCommand {
    core::ResourceID mesh_id;
    core::ResourceID material_id;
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
