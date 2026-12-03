#pragma once

#include "render_pass.h"

#include <string>
#include <vector>

namespace glab::rendering {

enum class RenderPipelineKind {
    Forward,
    Deferred,
};

struct RenderPipelineDesc {
    std::string name;
    RenderPipelineKind kind;
    std::vector<RenderPassDesc> passes;
};

struct RenderPipeline {
    std::string name;
    std::vector<RenderPass*> passes;
};

struct RenderPipelineTemplate {
    inline static const RenderPipelineDesc FORWARD = {
        "RenderPipeline::Forward", RenderPipelineKind::Forward, {RenderPassTemplate::MESH}};
};

}  // namespace glab::rendering
