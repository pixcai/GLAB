#pragma once

#include "core/id.h"
#include "rendering/shader.h"

namespace glab {

struct ResourceFactory {
    static core::ResourceID CreateCube(float size = 2.0f);
    static core::ResourceID CreateMaterial(rendering::ShaderType type);
};

}  // namespace glab
