#include "framebuffer.h"
#include "render_pass.h"
#include "render_queue.h"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

namespace glab::rendering {

MeshPass::MeshPass(Framebuffer& fbo) : m_fbo(fbo) {}

void MeshPass::Execute(const RenderQueue& queue, const Camera& camera) {
    Begin();
    for (auto& command : queue) {
        Draw(command, camera);
    }
    End();
}

void MeshPass::Begin() {
    auto [width, height] = m_fbo.GetSize();

    m_fbo.Bind();
    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void MeshPass::Draw(const RenderCommand& command, const Camera& camera) {
    auto material = resource_manager.Get<Material>(task.material_id);
    if (!material) {
        return;
    }
    auto shader = m_context.shader_manager->Get(material->shader_type, material->features);
    if (!shader) {
        return;
    }
    shader->Use();
    shader->SetUniform("view_matrix", camera.view_matrix);
    shader->SetUniform("projection_matrix", camera.projection_matrix);
    shader->SetUniform("color", material->base_color);
    if (material->shader_type == ShaderType::kPhong) {
        shader->SetUniform("camera_position", camera.position);
        shader->SetUniform("ambient_strength", material->ambient_strength);
        shader->SetUniform("specular_strength", material->specular_strength);
        shader->SetUniform("shininess", material->shininess);
    }
    if (task.light) {
        shader->SetUniform("light_direction", task.light->direction);
        shader->SetUniform("light_color", task.light->color);
    }
    for (auto& item : task.items) {
        shader->SetUniform("model_matrix", item.world_matrix);
        DrawItem(item, camera);
    }

    auto mesh = resource_manager.Get<mesh::Mesh>(item.mesh_id);
    if (!mesh) {
        return;
    }

    auto block = mesh->block;

    if (mesh->is_dirty && mesh->layout_type == VertexLayoutType::kDefault) {
        if (!block) {
            block = mesh->block = m_buffer_group.Allocate(mesh->vertices.size(), mesh->indices.size());
        }
        spdlog::debug("Prepare upload: {}", glGetError());
        m_buffer_group.Upload(block->id, mesh->vertices.data(), mesh->vertices.size(), mesh->indices.data(),
                              mesh->indices.size());
        mesh->is_dirty = false;
        spdlog::debug("Upload Mesh(id={})", item.mesh_id);
    }
    glDrawElementsBaseVertex(GL_TRIANGLES, block->index_count, GL_UNSIGNED_INT,
                             reinterpret_cast<void*>(block->index_offset), block->basevertex);
}

void MeshPass::End() { m_fbo.Unbind(); }

}  // namespace glab::rendering
