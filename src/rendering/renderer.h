#pragma once

#include "buffer_object.h"
#include "camera.h"
#include "collector.h"
#include "render_pass.h"
#include "render_pipeline.h"
#include "render_queue.h"
#include "resource_manager.h"
#include "scene/scene.h"

#include <memory>
#include <unordered_map>

#include <glad/gl.h>

namespace glab::rendering {

class Renderer {
public:
    Renderer();
    ~Renderer() = default;

    void BeginFrame();
    void Render(scene::Scene& scene, const Camera& camera);
    void EndFrame();

    void Resize(GLsizei width, GLsizei height);
    GLuint GetTextureID() const;

private:
    void BuildRenderPass(const RenderPassDesc& desc);
    void BuildRenderPipeline(const RenderPipelineDesc& desc);

    RenderBufferGroup m_buffer_group;
    RenderQueue m_queue;
    Collector m_collector;
    std::unordered_map<std::string, TextureHandle> m_textures;
    std::unordered_map<RenderPassKind, std::unique_ptr<RenderPass>> m_passes;
    std::unordered_map<RenderPassKind, RenderTarget> m_targets;
    std::unordered_map<RenderPipelineKind, RenderPipeline> m_pipelines;
    RenderPipelineKind m_active_pipeline;
    GLsizei m_width{0}, m_height{0};
    GLsync m_fence{nullptr};
};

}  // namespace glab::rendering
