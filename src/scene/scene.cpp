#include "common.h"
#include "node.h"
#include "rendering/camera.h"
#include "rendering/light.h"
#include "scene.h"

#include <spdlog/spdlog.h>

namespace glab::scene {

Scene::Scene() : id(SceneID::Generate()), root(CreateNode()) {
    spdlog::debug("Scene(id={})", id);
    // root->Add<rendering::Camera>();
    // active_camera = root.Get<rendering::Camera>();
    // root->Add<rendering::DirectionalLight>({});
}

Scene::~Scene() { spdlog::debug("~Scene(id={})", id); }

std::unique_ptr<Node> Scene::CreateNode() { return std::make_unique<Node>(); }

void Scene::AddNode(std::unique_ptr<Node> node) {
    if (!node->id.IsValid() || nodes.contains(node->id)) {
        return;
    }
    spdlog::debug("AddNode(id={})", node->id.value);
    root->children.push_back(node->id);
    node->parent = root->id;
    nodes.insert_or_assign(node->id, std::move(node));
}

void Scene::RemoveNode(NodeID id) {
    if (auto node = nodes.find(id); node != nodes.end()) {
        if (node->second->parent == root->id) {
            std::erase(root->children, id);
        } else {
            auto& parent = nodes[node->second->parent];
            std::erase(parent->children, id);
        }
        // node->second->parent.Reset();
    }
    nodes.erase(id);
}

void Scene::SetActiveCamera(rendering::Camera* camera) {
    if (!camera) {
        // active_camera = root->Get<rendering::Camera>();
    } else {
        active_camera = camera;
    }
}

}  // namespace glab::scene
