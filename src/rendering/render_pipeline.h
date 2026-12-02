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
    std::vector<RenderPassDesc> passes;
};

}  // namespace glab::rendering
