#pragma once

#include "core/id.h"

#include <memory>
#include <string>
#include <typeindex>
#include <unordered_map>

namespace glab {

enum class ResourceStatus {
    kLoading,
    kReady,
    kUnloading,
};

template <typename T>
struct Resource {
    T data;
    int ref_count{1};
    ResourceStatus status{ResourceStatus::kReady};
};

struct IResourceStore {
    virtual ~IResourceStore() = default;
};

template <typename T>
struct ResourceStore : public IResourceStore {
    std::unordered_map<core::ResourceID, Resource<T>> resources;
    std::unordered_map<std::string, core::ResourceID> name_id_map;
};

class ResourceManager {
public:
    template <typename T>
    void Acquire(core::ResourceID id) {
        if (auto store = GetStore<T>(); store != nullptr) {
            if (auto resource = store->resources.find(id); resource != nullptr) {
                ++resource->ref_count;
            }
        }
    }

    template <typename T>
    void Release(core::ResourceID id) {
        if (auto store = GetStore<T>(); store != nullptr) {
            if (auto resource = store->resources.find(id); resource != nullptr) {
                if (--resource->ref_count <= 0) {
                    store->resources.erase(id);
                }
            }
        }
    }

    template <typename T>
    T* Get(core::ResourceID id) {
        if (auto store = GetStore<T>(); store != nullptr) {
            if (auto it = store->resources.find(id); it != store->resources.end()) {
                return &it->second.data;
            }
        }
        return nullptr;
    }

    template <typename T>
    core::ResourceID Add(std::string name, T&& data) {
        auto store = GetStore<T>();

        if (!store) {
            m_stores.try_emplace(typeid(T), std::make_unique<ResourceStore<T>>());
            store = GetStore<T>();
        }
        if (auto it = store->name_id_map.find(name); it != store->name_id_map.end()) {
            return it->second;
        }
        auto id = core::ResourceID::Generate();
        store->resources.try_emplace(id, std::forward<T>(data));
        store->name_id_map.try_emplace(std::move(name), id);
        return id;
    }

    template <typename T>
    core::ResourceID Find(const std::string& name) {
        if (auto store = GetStore<T>(); store != nullptr) {
            if (auto it = store->name_id_map.find(name); it != store->name_id_map.end()) {
                return it->second;
            }
        }
        return {};
    }

private:
    template <typename T>
    ResourceStore<T>* GetStore() {
        if (auto it = m_stores.find(typeid(T)); it != m_stores.end()) {
            return static_cast<ResourceStore<T>*>(it->second.get());
        }
        return nullptr;
    }

    std::unordered_map<std::type_index, std::unique_ptr<IResourceStore>> m_stores;
};

inline ResourceManager resource_manager;

}  // namespace glab
