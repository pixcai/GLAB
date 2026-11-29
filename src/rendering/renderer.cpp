#include "mesh/vertex.h"
#include "render_queue.h"
#include "renderer.h"
#include "rendering/vertex_layout.h"
#include "resource_manager.h"
#include "scene/camera.h"
#include "shader.h"

#include <glad/gl.h>
#include <spdlog/spdlog.h>

namespace glab::rendering {

MeshRenderer::MeshRenderer(RenderContext& context)
    : m_context(context), m_buffer_group(mesh::default_layout, 4 * 1024 * 1024, 1024 * 1024) {}

void MeshRenderer::BeginFrame() {
    if (m_context.framebuffer) {
        auto [width, height] = m_context.framebuffer->GetSize();
        m_context.framebuffer->Bind();
        glViewport(0, 0, width, height);
        glClearColor(0.1451f, 0.1647f, 0.1961f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
    m_buffer_group.Bind();
}

void MeshRenderer::Render(const RenderTask& task, const scene::Camera& camera) {
    auto material = resource_manager.TryGet(task.material_id);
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
}

void MeshRenderer::DrawItem(const RenderItem& item, const scene::Camera& camera) {
    auto mesh = resource_manager.TryGet(item.mesh_id);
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
        spdlog::debug("Upload Mesh(index={}, generation={})", item.mesh_id.index, item.mesh_id.generation);
    }
    glDrawElementsBaseVertex(GL_TRIANGLES, block->index_count, GL_UNSIGNED_INT,
                             reinterpret_cast<void*>(block->index_offset), block->basevertex);
}

void MeshRenderer::EndFrame() {
    if (m_context.framebuffer) {
        m_context.framebuffer->Unbind();
    }
}

}  // namespace glab::rendering
