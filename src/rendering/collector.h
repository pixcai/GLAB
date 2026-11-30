#pragma once

#include "scene/scene.h"

namespace glab::rendering {

struct RenderQueue;

struct Collector {
    void Collect(scene::Scene& scene, RenderQueue& out_queue);
};

}  // namespace glab::rendering
