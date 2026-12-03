#include "render_pass.h"
#include "render_queue.h"
#include "resource_manager.h"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

namespace glab::rendering {

void MeshPass::Execute(RenderContext& context, const RenderQueue& queue) {
    Begin(context, queue);
    for (const auto& command : queue) {
        Draw(context, command);
    }
    End(context);
}

void MeshPass::Begin(RenderContext& context, const RenderQueue& queue) {
    target.framebuffer.Bind();
    glViewport(0, 0, target.width, target.height);
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void MeshPass::Draw(RenderContext& context, const RenderCommand& command) {
    auto mesh = ResourceManager::MeshLibrary::Get(command.mesh_id);
    auto block = mesh->block;
    glDrawElementsBaseVertex(GL_TRIANGLES, block->index_count, GL_UNSIGNED_INT,
                             reinterpret_cast<void*>(block->index_offset), block->basevertex);
}

void MeshPass::End(RenderContext& context) {}

}  // namespace glab::rendering
