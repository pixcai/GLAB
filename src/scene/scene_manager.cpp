#include "scene/scene.h"
#include "scene_manager.h"

#include <memory>

namespace glab::scene {

Scene& SceneManager::CreateScene() {
    auto scene = std::make_unique<scene::Scene>();
    auto [it, ok] = m_scenes.try_emplace(scene->id, std::move(scene));
    return *it->second;
}

Scene& SceneManager::GetActiveScene() {
    if (m_active_scene_id.IsValid()) {
        return *m_scenes[m_active_scene_id];
    }
    auto& scene = CreateScene();
    m_active_scene_id = scene.id;
    return scene;
}

void SceneManager::SetActiveScene(SceneID id) { m_active_scene_id = id; }

}  // namespace glab::scene
