#pragma once

#include "core/id.h"
#include "core/resource.h"
#include "rendering/material.h"
#include "rendering/mesh.h"
#include "rendering/shader.h"
#include "rendering/texture.h"

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace glab {

template <typename Asset>
class ResourceStore {
public:
    using AssetID = typename Asset::id_type;

    Asset* Get(AssetID id) {
        if (m_id_pool.Contains(id)) {
            return &m_resources[id.index]->asset;
        }
        return nullptr;
    }

    Asset* Get(std::string_view key) {
        if (auto it = m_key_id_map.find(std::string(key)); it != m_key_id_map.end()) {
            return Get(it->second);
        }
        return nullptr;
    }

    AssetID Add(Asset&& asset) {
        if (auto it = m_key_id_map.find(asset.key); it != m_key_id_map.end()) {
            auto& resource = m_resources[it->second.index];
            resource->asset = std::move(asset);
            return it->second;
        }
        auto id = m_id_pool.Acquire();
        auto resource = std::make_unique<core::Resource<Asset>>(std::move(asset));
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
        if (m_id_pool.Contains(id)) {
            if (auto ref_count = --m_resources[id.index]->ref_count; ref_count > 0) {
                return ref_count;
            }
            Remove(id);
        }
        return -1;
    }

    void Clear() {}

private:
    inline static core::IDPool<AssetID> m_id_pool;

    std::unordered_map<std::string, AssetID> m_key_id_map;
    std::vector<std::unique_ptr<core::Resource<Asset>>> m_resources;
};

struct ResourceManager {
    static void Init() {
        MeshLibrary::Init();
        MaterialLibrary::Init();
        TextureLibrary::Init();
        ShaderLibrary::Init();
    }

    static void Shutdown() {
        MeshLibrary::Shutdown();
        MaterialLibrary::Shutdown();
        TextureLibrary::Shutdown();
        ShaderLibrary::Shutdown();
    }

    struct IResourceLibrary {
        virtual ~IResourceLibrary() = default;
    };

    template <typename T>
    struct ResourceLibrary : public IResourceLibrary {
        using id_type = typename T::id_type;
        using asset_type = typename T::asset_type;

        static void Init() {}

        static void Shutdown() {
            m_store.Clear();
            m_entries.clear();
        }

        static T* Get(id_type id) {
            if (auto it = m_entries.find(id); it != m_entries.end()) {
                return &it->second;
            }
            return nullptr;
        }

        static void Destroy(id_type id) {
            if (auto it = m_entries.find(id); it != m_entries.end()) {
                m_store.Deref(it->second.asset_id);
                m_entries.erase(it);
            }
        }

    private:
        inline static ResourceStore<asset_type> m_store;
        inline static std::unordered_map<id_type, T> m_entries;
    };

    struct MeshLibrary : ResourceLibrary<rendering::Mesh> {
        static rendering::Mesh* Make(asset_type::id_type asset_id) { return nullptr; }
        static rendering::Mesh* Make(std::string_view asset_key) { return nullptr; }
    };

    struct MaterialLibrary : ResourceLibrary<rendering::Material> {
        static rendering::Material* Make(asset_type::id_type asset_id) { return nullptr; }
        static rendering::Material* Make(std::string_view asset_key) { return nullptr; }
    };

    struct TextureLibrary : ResourceLibrary<rendering::Texture> {
        static rendering::Texture* Make(asset_type::id_type asset_id) { return nullptr; }
        static rendering::Texture* Make(std::string_view asset_key) { return nullptr; }
    };

    struct ShaderLibrary : ResourceLibrary<rendering::Shader> {
        static rendering::Shader* GetOrCreate(std::string key);
    };
};

}  // namespace glab
