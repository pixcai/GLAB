#pragma once

#include "resource_manager.h"

namespace glab::scene {

struct MeshComponent {
    ResourceManager::MeshLibrary::ResourceHandle mesh;
    ResourceManager::MaterialLibrary::ResourceHandle material;
};

}  // namespace glab::scene
