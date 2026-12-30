#pragma once

#include <glad/gl.h>

namespace engine::rendering {

class RenderMesh {
public:
    RenderMesh();
    ~RenderMesh();

    void Upload() const;
    void Draw() const;

private:
    GLuint vao_{0}, vbo_{0}, ebo_{0};
};

}  // namespace engine::rendering
