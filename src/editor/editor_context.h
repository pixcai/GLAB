#pragma once

#include "event_manager.h"
#include "rendering/renderer.h"
#include "rendering/shader_manager.h"
#include "scene/scene_manager.h"

namespace glab::editor {

struct EditorContext {
    EventManager* event_manager{nullptr};
    rendering::ShaderManager* shader_manager{nullptr};
    scene::SceneManager* scene_manager{nullptr};
    rendering::RenderContext* render_context{nullptr};
};

}  // namespace glab::editor
