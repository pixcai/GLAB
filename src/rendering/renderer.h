#pragma once

#include "buffer_object.h"
#include "camera.h"
#include "collector.h"
#include "framebuffer.h"
#include "render_pass.h"
#include "render_queue.h"
#include "scene/scene.h"

namespace glab::rendering {

struct RenderContext;

class Renderer {
public:
    Renderer(RenderContext& context);
    ~Renderer() = default;

    void BeginFrame();
    void Render(scene::Scene& scene, const Camera& camera);
    void EndFrame();

    void Resize(GLsizei width, GLsizei height);
    GLuint GetTextureID() const { return m_fbo.color_texture.GetID(); }

private:
    Framebuffer m_fbo;
    RenderContext& m_context;
    RenderBufferGroup m_buffer_group;
    RenderQueue m_render_queue;
    Collector m_collector;
    MeshPass m_mesh_pass;
};

}  // namespace glab::rendering
