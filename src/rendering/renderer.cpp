#include "camera.h"
#include "mesh/vertex.h"
#include "renderer.h"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

namespace glab::rendering {

Renderer::Renderer() : m_buffer_group(mesh::default_layout, 4 * 1024 * 1024, 1024 * 1024), m_mesh_pass(m_fbo) {}

void Renderer::Render(scene::Scene& scene, const Camera& camera) {
    m_buffer_group.Bind();

    glClearColor(0.1451f, 0.1647f, 0.1961f, 1.0f);
    m_collector.Collect(scene, m_queue);
}

}  // namespace glab::rendering
