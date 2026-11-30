#pragma once

#include <glad/gl.h>

namespace glab::rendering {

class ShaderManager;

struct RenderContext {
    GLsizei width{1}, height{1};
    ShaderManager* shader_manager{nullptr};
};

}  // namespace glab::rendering
