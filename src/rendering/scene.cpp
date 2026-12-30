#include "scene.h"

namespace engine::rendering {

Scene::Scene() {}

Scene::~Scene() {}

void Scene::Add(std::shared_ptr<Object> object) {}

void Scene::Remove(ObjectID id) {}

std::shared_ptr<Object> Scene::Find() { return nullptr; }

const std::shared_ptr<Object> Scene::Find() const { return nullptr; }

}  // namespace engine::rendering
