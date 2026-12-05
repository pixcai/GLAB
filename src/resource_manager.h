#pragma once

#include "rendering/material.h"
#include "rendering/mesh.h"
#include "rendering/shader.h"
#include "rendering/texture.h"

namespace glab {

struct ResourceManager {
    static void Init() {
        rendering::ShaderLibrary::Init();
        rendering::TextureLibrary::Init();
        rendering::MaterialLibrary::Init();
        rendering::MeshLibrary::Init();
    }

    static void Shutdown() {
        rendering::MeshLibrary::Shutdown();
        rendering::MaterialLibrary::Shutdown();
        rendering::TextureLibrary::Shutdown();
        rendering::ShaderLibrary::Shutdown();
    }
};

}  // namespace glab
