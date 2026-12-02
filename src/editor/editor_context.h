#pragma once

#include "event_manager.h"
#include "scene/scene_manager.h"

namespace glab::editor {

struct EditorContext {
    EventManager* event_manager{nullptr};
    scene::SceneManager* scene_manager{nullptr};
};

}  // namespace glab::editor
