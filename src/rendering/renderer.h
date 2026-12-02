#pragma once

#include "buffer_object.h"
#include "camera.h"
#include "collector.h"
#include "render_pass.h"
#include "render_pipeline.h"
#include "render_queue.h"
#include "scene/scene.h"
#include "texture.h"

#include <memory>
#include <unordered_map>
#include <vector>

namespace glab::rendering {

class Renderer {
public:
    Renderer();
    ~Renderer() = default;

    void Render(scene::Scene& scene, const Camera& camera);

    void Resize(GLsizei width, GLsizei height);
    GLuint GetTextureID() const;

private:
    RenderBufferGroup m_buffer_group;
    RenderQueue m_queue;
    Collector m_collector;
    std::unordered_map<std::string, Texture> m_textures;
    std::vector<std::unique_ptr<IRenderPass>> m_passes;
    std::unordered_map<RenderPassKind, RenderTarget> m_targets;
    std::unordered_map<RenderPipelineKind, std::vector<IRenderPass*>> m_pipelines;
    RenderPipelineKind m_active_pipeline;
};

}  // namespace glab::rendering
