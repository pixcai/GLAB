#include "camera.h"
#include "geometry/vertex.h"
#include "renderer.h"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

namespace glab::rendering {

Renderer::Renderer() : m_buffer_group(geometry::default_layout, 4 * 1024 * 1024, 1024 * 1024) {}

void Renderer::Render(scene::Scene& scene, const Camera& camera) {
    m_buffer_group.Bind();

    glClearColor(0.1451f, 0.1647f, 0.1961f, 1.0f);
    m_collector.Collect(scene, m_queue);
}

void Renderer::Resize(GLsizei width, GLsizei height) {}

GLuint Renderer::GetTextureID() const { return 0; }

}  // namespace glab::rendering
