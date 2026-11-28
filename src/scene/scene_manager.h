#pragma once

#include "scene.h"

#include <unordered_map>

namespace glab::scene {

class SceneManager {
public:
    Scene& CreateScene();
    Scene& GetActiveScene();
    void SetActiveScene(SceneID id);

private:
    SceneID m_active_scene_id;
    std::unordered_map<SceneID, Scene> m_scenes;
};

}  // namespace glab::scene
