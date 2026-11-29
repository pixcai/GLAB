#pragma once

#include "editor_context.h"
#include "editor_ui.h"
#include "rendering/shader_manager.h"
#include "scene/scene_manager.h"

#include <memory>
#include <vector>

namespace glab::editor {

class Editor {
public:
    Editor(EventManager* event_manager);
    ~Editor();

    void BeginFrame();
    void Render();
    void EndFrame();

private:
    rendering::ShaderManager m_shader_manager;
    scene::SceneManager m_scene_manager;
    rendering::RenderContext m_render_context;
    EditorContext m_context;
    std::vector<std::unique_ptr<EditorUI>> m_widgets;
};

}  // namespace glab::editor
