#pragma once

#include "camera.h"
#include "framebuffer.h"
#include "render_queue.h"

namespace glab::rendering {

struct MeshPass {
    MeshPass(Framebuffer& fbo);
    ~MeshPass() = default;

    void Execute(const RenderQueue& queue, const Camera& camera);

private:
    void Begin();
    void Draw(const RenderCommand& command, const Camera& camera);
    void End();

    Framebuffer& m_fbo;
};

}  // namespace glab::rendering
