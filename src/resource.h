#pragma once

#include "core/pool.h"

#include <string>
#include <utility>

namespace glab {

struct Asset {
    std::string key;
    virtual ~Asset() = default;
};

enum class ResourceStatus {
    Loading,
    Error,
    Ok,
    Unloaded,
};

template <typename Asset>
class ResourcePool {
public:
    struct ResourceData {
        Asset asset;
        int ref_count{1};
        ResourceStatus status{ResourceStatus::Ok};
    };

    using id_type = core::Pool<ResourceData>::id_type;
    using resource_type = core::Pool<ResourceData>::Item;

    resource_type* Get(id_type id) { return m_pool.Get(id); }

    resource_type* Get(std::string_view key) {
        if (auto it = m_key_id_map.find(std::string(key)); it != m_key_id_map.end()) {
            return Get(it->second);
        }
        return nullptr;
    }

    resource_type* Allocate() { return m_pool.Allocate(); }

    void Deallocate(id_type id) { m_pool.Deallocate(id); }

    bool TryEmplace(id_type id, Asset&& asset) {
        auto key = asset.key;
        if (key.empty() || m_key_id_map.contains(key)) {
            return false;
        }
        if (auto item = Get(id); item != nullptr) {
            item->data = std::make_unique<ResourceData>(std::move(asset));
            m_key_id_map.try_emplace(key, id);
            return true;
        }
        return false;
    }

    int IncRef(id_type id) {
        if (auto item = m_pool.Get(id); item != nullptr) {
            if (!item->data) {
                // Allocate-only
                return 0;
            }
            return ++item->data->ref_count;
        }
        // Not found
        return -1;
    }

    int DecRef(id_type id) {
        if (auto item = m_pool.Get(id); item != nullptr) {
            if (!item->data) {
                // Allocate-only
                return 0;
            }
            if (auto ref_count = --item->data->ref_count; ref_count > 0) {
                return ref_count;
            }
            m_key_id_map.erase(item->data->asset.key);
            m_pool.Deallocate(id);
        }
        // ID already deallocated
        return -1;
    }

    void Clear() {
        m_key_id_map.clear();
        m_pool.Clear();
    }

private:
    core::Pool<ResourceData> m_pool;
    std::unordered_map<std::string, id_type> m_key_id_map;
};

template <typename Instance, typename Asset>
class ResourceLibrary {
public:
    struct Resource {
        using id_type = core::ID<Instance>;
        using resource_id_type = ResourcePool<Asset>::id_type;

        std::string name;
        id_type id;
        resource_id_type resource_id;

        virtual ~Resource() = default;
    };

    static void Init() {}

    static void Shutdown() {
        name_id_map.clear();
        instance_pool.Clear();
        resource_pool.Clear();
    }

    static Instance* Get(Resource::id_type id) {
        if (auto item = instance_pool.Get(id); item != nullptr) {
            return item->data.get();
        }
        return nullptr;
    }

    static Instance* Get(std::string_view name) {
        if (auto it = name_id_map.find(std::string(name)); it != name_id_map.end()) {
            return Get(it->second);
        }
        return nullptr;
    }

    static auto TryEmplace(Resource::resource_id_type resource_id, Asset&& asset) {
        return resource_pool.TryEmplace(resource_id, std::move(asset));
    }

    struct ResourceHandle {
        ResourceHandle() {}

        ResourceHandle(Instance* instance) : m_instance(instance) {
            if (m_instance) {
                resource_pool.IncRef(m_instance->resource_id);
            }
        }

        ~ResourceHandle() {
            if (m_instance) {
                Destroy(m_instance);
                m_instance = nullptr;
            }
        }

        ResourceHandle(const ResourceHandle& other) : m_instance(other.m_instance) {
            if (m_instance) {
                resource_pool.IncRef(m_instance->resource_id);
            }
        }

        ResourceHandle& operator=(const ResourceHandle& other) {
            if (m_instance) {
                Destroy(m_instance);
            }
            m_instance = other.m_instance;
            if (m_instance) {
                resource_pool.IncRef(m_instance->resource_id);
            }
        }

        ResourceHandle(ResourceHandle&& other) noexcept : m_instance(std::exchange(other.m_instance, nullptr)) {}

        ResourceHandle& operator=(ResourceHandle&& other) noexcept {
            if (this == &other) {
                return *this;
            }
            m_instance = std::exchange(other.m_instance, nullptr);
            return *this;
        }

        bool IsValid() const { return m_instance != nullptr; }

        Instance* operator->() { return m_instance; }
        const Instance* operator->() const { return m_instance; }

    private:
        Instance* m_instance{nullptr};
    };

protected:
    static void Destroy(Instance* instance) {
        name_id_map.erase(instance->name);
        instance_pool.Deallocate(instance->id);
        resource_pool.DecRef(instance->resource_id);
    }

    inline static ResourcePool<Asset> resource_pool;
    inline static core::Pool<Instance> instance_pool;
    inline static std::unordered_map<std::string, typename Resource::id_type> name_id_map;
};

}  // namespace glab
