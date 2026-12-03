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
#include <utility>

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

    AssetID GetID(std::string_view key) const {
        if (auto it = m_key_id_map.find(std::string(key)); it != m_key_id_map.end()) {
            return it->second;
        }
        return {};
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

    bool Contains(AssetID id) { return m_id_pool.Contains(id); }

    void Clear() {
        m_key_id_map.clear();
        m_resources.clear();
    }

private:
    inline static core::IDPool<AssetID> m_id_pool;

    std::unordered_map<std::string, AssetID> m_key_id_map;
    std::vector<std::unique_ptr<core::Resource<Asset>>> m_resources;
};

template <typename T>
struct ResourceLibrary {
    using id_type = typename T::id_type;
    using asset_type = typename T::asset_type;

    static void Init() {}

    static void Shutdown() { Clear(); }

    static void Clear() {
        m_store.Clear();
        m_entries.clear();
    }

    static asset_type::id_type Add(asset_type&& asset) { return m_store.Add(std::move(asset)); }

    static T* Get(id_type id) {
        if (auto it = m_entries.find(id); it != m_entries.end()) {
            return &it->second;
        }
        return nullptr;
    }

    static T* Get(std::string_view name) {
        if (auto it = m_names.find(std::string(name)); it != m_names.end()) {
            return it->second;
        }
        return nullptr;
    }

    struct ResourceHandle {
        ResourceHandle() {}
        ResourceHandle(T* item) : m_item(item) { m_store.Incref(m_item->asset_id); }

        ~ResourceHandle() {
            if (m_item) {
                Destroy(m_item);
                m_item = nullptr;
            }
        }

        ResourceHandle(const ResourceHandle& other) = delete;
        ResourceHandle& operator=(const ResourceHandle& other) = delete;

        ResourceHandle(ResourceHandle&& other) noexcept : m_item(std::exchange(other.m_item, nullptr)) {}
        ResourceHandle& operator=(ResourceHandle&& other) noexcept {
            if (this == &other) {
                return *this;
            }
            m_item = std::exchange(other.m_item, nullptr);
            return *this;
        }

        bool IsValid() const { return m_item != nullptr; }

        T* operator->() { return m_item; }
        const T* operator->() const { return m_item; }

    private:
        T* m_item{nullptr};
    };

protected:
    static void Destroy(T* item) {
        m_store.Deref(item->asset_id);
        m_entries.erase(item->id);
    }

    inline static ResourceStore<asset_type> m_store;
    inline static std::unordered_map<id_type, T> m_entries;
    inline static std::unordered_map<std::string, T*> m_names;
};

struct ResourceManager {
    static void Init() {
        ShaderLibrary::Init();
        TextureLibrary::Init();
        MaterialLibrary::Init();
        MeshLibrary::Init();
    }

    static void Shutdown() {
        MeshLibrary::Shutdown();
        MaterialLibrary::Shutdown();
        TextureLibrary::Shutdown();
        ShaderLibrary::Shutdown();
    }

    struct MeshLibrary : ResourceLibrary<rendering::Mesh> {
        static void Init();
        static ResourceHandle Make(std::string name, std::string_view asset_key);
    };

    struct MaterialLibrary : ResourceLibrary<rendering::Material> {
        static void Init();
        static ResourceHandle Make(std::string name, std::string_view asset_key);
    };

    struct TextureLibrary : ResourceLibrary<rendering::Texture> {
        static ResourceHandle Make(std::string name, std::string_view asset_key);
    };

    struct ShaderLibrary : ResourceLibrary<rendering::Shader> {
        static void Clear() {
            ResourceLibrary<rendering::Shader>::Clear();
            m_shaders.clear();
        }

        static ResourceHandle Make(std::string_view key, int features = 0);

    private:
        static void Destroy(rendering::Shader* shader) {
            ResourceLibrary<rendering::Shader>::Destroy(shader);
            m_shaders.erase(shader->cache_key);
        }

        inline static std::unordered_map<std::size_t, id_type> m_shaders;
    };
};

using MeshHandle = ResourceManager::MeshLibrary::ResourceHandle;
using MaterialHandle = ResourceManager::MaterialLibrary::ResourceHandle;
using TextureHandle = ResourceManager::TextureLibrary::ResourceHandle;
using ShaderHandle = ResourceManager::ShaderLibrary::ResourceHandle;

}  // namespace glab
