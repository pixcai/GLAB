#include "scene/scene.h"
#include "scene_manager.h"

namespace glab::scene {

Scene& SceneManager::CreateScene() {
    scene::Scene scene;
    auto id = scene.id;

    m_scenes.insert_or_assign(id, std::move(scene));
    return m_scenes[id];
}

Scene& SceneManager::GetActiveScene() {
    if (m_active_scene_id.IsValid()) {
        return m_scenes[m_active_scene_id];
    }
    auto& scene = CreateScene();
    m_active_scene_id = scene.id;
    return scene;
}

void SceneManager::SetActiveScene(SceneID id) { m_active_scene_id = id; }

}  // namespace glab::scene
