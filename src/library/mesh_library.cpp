#include "mesh/mesh.h"
#include "resource_manager.h"

#include <unordered_map>

namespace glab {

mesh::Mesh* MeshManager::Get(mesh::MeshID id) {
    if (auto it = m_meshes.find(id); it != m_meshes.end()) {
        return &it->second;
    }
    return nullptr;
}

mesh::Mesh* MeshManager::Create(core::SlotID<core::MeshAsset> asset_id) {
    auto& store = GetStore();
    auto asset = store.Get(asset_id);
    if (!asset) {
        return nullptr;
    }
    auto id = mesh::MeshID::Generate();
    m_meshes.try_emplace(id, id);
    store.Incref(asset_id);
    return Get(id);
}

void MeshManager::Destroy(mesh::MeshID id) {
    if (auto mesh = Get(id); mesh != nullptr) {
        if (GetStore().Deref(mesh->asset_id) <= 0) {
            m_meshes.erase(id);
        }
    }
}

}  // namespace glab
