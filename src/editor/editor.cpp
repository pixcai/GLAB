#include "editor.h"
#include "editor/views/outliner.h"
#include "editor/views/properties.h"
#include "editor/views/view3d.h"
#include "rendering/shader.h"

namespace glab::editor {

Editor::Editor(EventManager* event_manager) {
    m_shader_manager.Set(rendering::ShaderType::kBasic,
                         {{GL_VERTEX_SHADER, "mesh.vert"}, {GL_FRAGMENT_SHADER, "mesh.frag"}});
    m_shader_manager.Set(rendering::ShaderType::kPhong,
                         {{GL_VERTEX_SHADER, "phong.vert"}, {GL_FRAGMENT_SHADER, "phong.frag"}});

    m_context.event_manager = event_manager;
    m_context.shader_manager = &m_shader_manager;
    m_context.scene_manager = &m_scene_manager;

    m_render_context.shader_manager = &m_shader_manager;
    m_context.render_context = &m_render_context;

    m_widgets.emplace_back(std::make_unique<View3D>(m_context));
    m_widgets.emplace_back(std::make_unique<Outliner>());
    m_widgets.emplace_back(std::make_unique<Properties>());
}

Editor::~Editor() {}

void Editor::BeginFrame() {}

void Editor::Render() {
    for (auto& widget : m_widgets) {
        widget->Render(m_context);
    }
}

void Editor::EndFrame() {}

}  // namespace glab::editor
