#pragma once

#include "common.h"
#include "node.h"
#include "rendering/camera.h"

#include <unordered_map>

namespace glab::scene {

struct Scene {
    Scene();
    ~Scene();

    Node CreateNode();
    void AddNode(Node&& node);
    void RemoveNode(NodeID id);

    std::size_t GetNodeCount() const { return nodes.size(); }
    rendering::Camera& GetActiveCamera() { return *root.Get<rendering::Camera>(); }
    void SetActiveCamera(rendering::Camera* camera);

    SceneID id;
    Node root;
    std::unordered_map<NodeID, Node> nodes;

    rendering::Camera* active_camera;
};

}  // namespace glab::scene
