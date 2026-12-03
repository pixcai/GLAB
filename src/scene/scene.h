#pragma once

#include "common.h"
#include "node.h"
#include "rendering/camera.h"

#include <memory>
#include <unordered_map>

namespace glab::scene {

struct Scene {
    Scene();
    ~Scene();

    std::unique_ptr<Node> CreateNode();
    void AddNode(std::unique_ptr<Node> node);
    void RemoveNode(NodeID id);

    std::size_t GetNodeCount() const { return nodes.size(); }
    rendering::Camera& GetActiveCamera() { return *active_camera; }
    void SetActiveCamera(rendering::Camera* camera);

    SceneID id;
    std::unique_ptr<Node> root;
    std::unordered_map<NodeID, std::unique_ptr<Node>> nodes;

    rendering::Camera* active_camera;
};

}  // namespace glab::scene
