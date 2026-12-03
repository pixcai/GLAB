#pragma once

#include "framebuffer.h"
#include "render_context.h"
#include "render_queue.h"
#include "resource_manager.h"

#include <string>
#include <unordered_map>
#include <vector>

#include <glad/gl.h>

namespace glab::rendering {

struct RenderTarget {
    GLsizei width, height;
    Framebuffer framebuffer;
    std::unordered_map<std::string, TextureHandle> inputs;
    std::vector<TextureHandle> outputs;
};

enum class RenderPassKind {
    Mesh,
};

struct RenderPassDesc {
    std::string name;
    RenderPassKind kind;
    std::string shader_name;
    std::unordered_map<std::string, std::string> inputs;
    std::vector<std::string> outputs;
};

struct RenderPass {
    virtual ~RenderPass() = default;
    virtual void Execute(RenderContext& context, const RenderQueue& queue) = 0;

    std::string name;
    RenderTarget target;
    ShaderHandle shader;
};

struct MeshPass : public RenderPass {
    void Execute(RenderContext& context, const RenderQueue& queue) override;

private:
    void Begin(RenderContext& context, const RenderQueue& queue);
    void Draw(RenderContext& context, const RenderCommand& command);
    void End(RenderContext& context);
};

struct RenderPassTemplate {
    inline static const RenderPassDesc MESH = {
        "RenderPass::Mesh", RenderPassKind::Mesh, "phong", {}, {"builtin/color_rgba8"}};
};

}  // namespace glab::rendering
