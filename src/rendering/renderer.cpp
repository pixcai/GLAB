#include "camera.h"
#include "geometry/vertex.h"
#include "render_pass.h"
#include "render_pipeline.h"
#include "renderer.h"
#include "resource_manager.h"

#include <stdexcept>

#include <glad/gl.h>
#include <spdlog/spdlog.h>

namespace glab::rendering {

Renderer::Renderer() : m_buffer_group(geometry::default_layout, 4 * 1024 * 1024, 1024 * 1024) {
    BuildRenderPipeline(RenderPipelineTemplate::FORWARD);
}

void Renderer::BeginFrame() {
    if (m_fence) {
        while (true) {
            GLenum result = glClientWaitSync(m_fence, 0, 0);
            if (result == GL_ALREADY_SIGNALED || result == GL_CONDITION_SATISFIED) {
                break;
            }
            if (result == GL_WAIT_FAILED) {
                throw std::runtime_error("Wait GPU sync failed");
            }
        }
        glDeleteSync(m_fence);
        m_fence = nullptr;
    }
}

void Renderer::Render(scene::Scene& scene, const Camera& camera) {
    m_buffer_group.Bind();

    glClearColor(0.1451f, 0.1647f, 0.1961f, 1.0f);
    m_queue.Clear();
    m_collector.Collect(scene, m_queue);
}

void Renderer::EndFrame() { m_fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0); }

void Renderer::Resize(GLsizei width, GLsizei height) {
    m_width = width;
    m_height = height;
}

GLuint Renderer::GetTextureID() const {
    return m_pipelines.at(m_active_pipeline).passes.back()->target.outputs[0]->GetID();
}

void Renderer::BuildRenderPass(const RenderPassDesc& desc) {
    if (m_passes.contains(desc.kind)) {
        return;
    }
    std::unique_ptr<RenderPass> pass;
    switch (desc.kind) {
        case RenderPassKind::Mesh:
            pass = std::make_unique<MeshPass>();
            break;
    }
    pass->name = desc.name;
    pass->shader = ResourceManager::ShaderLibrary::Make(desc.shader_name);
    pass->target.width = m_width;
    pass->target.height = m_height;
    for (auto& [name, key] : desc.inputs) {
        pass->target.inputs.try_emplace(name, ResourceManager::TextureLibrary::Get(key));
    }
    for (auto& key : desc.outputs) {
        pass->target.outputs.emplace_back(ResourceManager::TextureLibrary::Get(key));
    }
    m_passes.try_emplace(desc.kind, std::move(pass));
}

void Renderer::BuildRenderPipeline(const RenderPipelineDesc& desc) {
    if (m_pipelines.contains(desc.kind)) {
        return;
    }

    RenderPipeline pipeline;
    pipeline.name = desc.name;
    for (const auto& pass : desc.passes) {
        BuildRenderPass(pass);
        pipeline.passes.push_back(m_passes[pass.kind].get());
    }
    m_pipelines.try_emplace(desc.kind, std::move(pipeline));
}

}  // namespace glab::rendering
