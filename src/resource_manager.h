#pragma once

#include "core/id.h"
#include "core/resource.h"
#include "mesh/mesh.h"
#include "rendering/material.h"
#include "rendering/shader.h"
#include "rendering/texture.h"

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace glab {

template <typename AssetT>
class ResourceStore {
public:
    using AssetID = core::SlotID<AssetT>;

    AssetT* Get(AssetID id) {
        if (m_id_pool.Contains(id)) {
            return &m_resources[id.index]->asset;
        }
        return nullptr;
    }

    AssetT* Get(std::string_view key) {
        if (auto it = m_key_id_map.find(std::string(key)); it != m_key_id_map.end()) {
            return Get(it->second);
        }
        return nullptr;
    }

    AssetID Add(AssetT&& asset) {
        if (auto it = m_key_id_map.find(asset.key); it != m_key_id_map.end()) {
            auto& resource = m_resources[it->second.index];
            resource->asset = std::move(asset);
            return it->second;
        }
        auto id = m_id_pool.Acquire();
        auto resource = std::make_unique<core::Resource<AssetT>>(std::move(asset));
        m_key_id_map.try_emplace(asset.key, id);
        if (id.index < m_resources.size()) {
            m_resources[id.index] = std::move(resource);
        } else {
            m_resources.emplace_back(std::move(resource));
        }
        return id;
    }

    void Remove(AssetID id) {
        if (!m_id_pool.Contains(id)) {
            return;
        }
        m_id_pool.Release(id);
        m_key_id_map.erase(m_resources[id.index]->asset.key);
        m_resources[id.index] = nullptr;
    }

    void Remove(std::string_view key) {
        if (auto it = m_key_id_map.find(std::string(key)); it != m_key_id_map.end()) {
            Remove(it->second);
        }
    }

    int Incref(AssetID id) {
        if (!m_id_pool.Contains(id)) {
            return 0;
        }
        return ++m_resources[id.index]->ref_count;
    }

    int Deref(AssetID id) {
        if (!m_id_pool.Contains(id)) {
            return 0;
        }
        auto ref_count = --m_resources[id.index]->ref_count;
        if (ref_count <= 0) {
            Remove(id);
        }
        return ref_count;
    }

private:
    inline static core::IDPool<AssetID> m_id_pool;

    std::unordered_map<std::string, AssetID> m_key_id_map;
    std::vector<std::unique_ptr<core::Resource<AssetT>>> m_resources;
};

struct MeshManager {
    static ResourceStore<core::MeshAsset>& GetStore() { return m_store; }
    static mesh::Mesh* Get(mesh::MeshID id);
    static mesh::Mesh* Create(core::MeshAssetID asset_id);
    static void Destroy(mesh::MeshID id);

private:
    inline static ResourceStore<core::MeshAsset> m_store;
    inline static std::unordered_map<mesh::MeshID, mesh::Mesh> m_meshes;
};

struct MaterialManager {
    static ResourceStore<core::MaterialAsset>& GetStore() { return m_store; }
    static rendering::Material* Get(rendering::MaterialID id);
    static rendering::Material* Create(core::MaterialAssetID asset_id);
    static void Destroy(rendering::MaterialID id);

private:
    inline static ResourceStore<core::MaterialAsset> m_store;
    inline static std::unordered_map<rendering::MaterialID, rendering::Material> m_materials;
};

struct TextureManager {
    static ResourceStore<core::TextureAsset>& GetStore() { return m_store; }
    static rendering::Texture* Get(rendering::TextureID id);
    static rendering::Texture* Create(core::TextureAssetID asset_id);
    static void Destroy(rendering::TextureID id);

private:
    inline static ResourceStore<core::TextureAsset> m_store;
    inline static std::unordered_map<rendering::TextureID, rendering::Texture> m_textures;
};

struct ShaderManager {
    static ResourceStore<core::ShaderAsset>& GetStore() { return m_store; }
    static rendering::Shader* Get(rendering::ShaderID id);
    static rendering::Shader* GetOrCreate(std::string key);

private:
    inline static ResourceStore<core::ShaderAsset> m_store;
    inline static std::unordered_map<rendering::ShaderID, rendering::Shader> m_shaders;
};

}  // namespace glab
