#pragma once

#include "framebuffer.h"
#include "render_context.h"
#include "render_queue.h"
#include "shader.h"

#include <string>
#include <unordered_map>
#include <vector>

#include <glad/gl.h>

namespace glab::rendering {

struct RenderTarget {
    GLsizei width, height;
    Framebuffer framebuffer;
    std::unordered_map<std::string, TextureID> inputs;
    std::vector<TextureID> outputs;
};

enum class RenderTextureKind {
    Color,
    Depth,
    Normal,
    MetallicRoughness,
};

enum class RenderPassKind {
    Mesh,
    Shadow,
    GBuffer,
    Lighting,
    Tonemap,
};

struct RenderPassDesc {
    std::string name;
    RenderPassKind kind;
    ShaderID shader_id;
    std::unordered_map<std::string, RenderTextureKind> inputs;
    std::vector<RenderTextureKind> outputs;
};

struct RenderPass {
    virtual ~RenderPass() = default;
    virtual void Execute(RenderContext& context, const RenderQueue& queue) = 0;

    std::string name;
    RenderTarget target;
    ShaderID shader_id;
};

struct MeshPass : public RenderPass {
    void Execute(RenderContext& context, const RenderQueue& queue) override;

private:
    void Begin(RenderContext& context, const RenderQueue& queue);
    void Draw(RenderContext& context, const RenderCommand& command);
    void End(RenderContext& context);
};

}  // namespace glab::rendering
