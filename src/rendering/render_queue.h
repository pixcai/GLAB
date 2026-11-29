#pragma once

#include "render_item.h"
#include "rendering/light.h"
#include "rendering/material.h"

#include <vector>

namespace glab::rendering {

struct RenderTask {
    MaterialID material_id;
    std::vector<RenderItem> items;
    DirectionalLight* light{nullptr};
};

struct RenderQueue {
    std::vector<RenderTask> opaque;
    std::vector<RenderTask> transparent;
};

}  // namespace glab::rendering
