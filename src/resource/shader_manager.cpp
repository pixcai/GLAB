#include "resource_manager.h"

namespace glab {

rendering::Shader* ShaderManager::Get(rendering::ShaderID id) {
    if (auto it = m_shaders.find(id); it != m_shaders.end()) {
        return &it->second;
    }
    return nullptr;
}

rendering::Shader* ShaderManager::GetOrCreate(std::string key) {
    auto& store = GetStore();
    auto asset = store.Get(key);
    if (!asset) {
        return nullptr;
    }
    return nullptr;
}

}  // namespace glab
