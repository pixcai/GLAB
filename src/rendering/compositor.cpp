#include "compositor.h"
#include "scene/scene.h"

namespace glab::rendering {

Compositor::Compositor(RenderContext& context) : m_mesh_renderer(context) {}

void Compositor::BeginFrame() {
    m_queue.opaque.clear();
    m_queue.transparent.clear();
    m_framebuffer.Bind();
    auto [width, height] = m_framebuffer.GetSize();
    glViewport(0, 0, width, height);
    glClearColor(0.1451f, 0.1647f, 0.1961f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    m_mesh_renderer.BeginFrame();
}

void Compositor::Render(scene::Scene& scene) {
    m_collector.Collect(scene, m_queue);

    auto& camera = scene.GetActiveCamera();

    for (auto& task : m_queue.opaque) {
        m_mesh_renderer.Render(task, camera);
    }
    for (auto& task : m_queue.transparent) {
        m_mesh_renderer.Render(task, camera);
    }
}

void Compositor::EndFrame() {
    m_mesh_renderer.EndFrame();
    m_framebuffer.Unbind();
}

}  // namespace glab::rendering
