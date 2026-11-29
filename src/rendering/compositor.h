#pragma once

#include "collector.h"
#include "framebuffer.h"
#include "render_queue.h"
#include "renderer.h"
#include "scene/scene.h"

namespace glab {

namespace rendering {

class Compositor {
public:
    Compositor(RenderContext& context);
    ~Compositor() = default;

    void BeginFrame();
    void Render(scene::Scene& scene);
    void EndFrame();

    void Resize(GLsizei width, GLsizei height) { m_framebuffer.Resize(width, height); }
    GLuint GetTexture() const { return m_framebuffer.color_texture.GetID(); }

private:
    RenderQueue m_queue;
    Collector m_collector;
    Framebuffer m_framebuffer;
    MeshRenderer m_mesh_renderer;
};

}  // namespace rendering

}  // namespace glab
