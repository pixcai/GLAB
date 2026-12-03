#include "collector.h"
#include "light.h"
#include "render_queue.h"
#include "rendering/render_queue.h"
#include "scene/components/mesh_component.h"
#include "scene/scene.h"

namespace glab::rendering {

void Collector::Collect(scene::Scene& scene, RenderQueue& out_queue) {
    RenderCommand command;
    // DirectionalLight* light = scene.root.Get<DirectionalLight>();

    for (auto& [_, node] : scene.nodes) {
        if (auto component = node->Get<scene::MeshComponent>(); component != nullptr) {
            command.mesh_id = component->mesh->id;
            command.material_id = component->material->id;
            command.light = nullptr;
            command.world_matrix = node->transform.world_matrix;
            out_queue.Submit(command);
        }
    }
}

}  // namespace glab::rendering
