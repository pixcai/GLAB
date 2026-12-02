#pragma once

#include "id.h"

#include <string>
#include <utility>

#include <spdlog/spdlog.h>

namespace glab::core {

enum class ResourceStatus {
    Loading,
    Ready,
    Unloaded,
};

template <typename T>
struct Asset {
    using id_type = SlotID<T>;

    Asset(std::string key) : key(std::move(key)) {}
    virtual ~Asset() = default;

    std::string key;
};

template <typename T>
struct Resource {
    Resource(T&& asset) : asset(std::move(asset)) { spdlog::debug("Create Resource(key={})", this->asset.key); }
    ~Resource() { spdlog::debug("Destroy Resource(key={})", this->asset.key); }

    T asset;
    int ref_count{0};
    ResourceStatus status{ResourceStatus::Ready};
};

}  // namespace glab::core
