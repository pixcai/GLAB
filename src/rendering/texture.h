#pragma once

#include "core/id.h"
#include "core/resource.h"

#include <glad/gl.h>

namespace glab::rendering {

class Texture;

using TextureID = core::ID<Texture>;

class Texture {
public:
    enum class Format {
        RGBA8,
        Depth24,
    };

    TextureID id;
    core::TextureAssetID asset_id;

    Texture() : Texture(GL_TEXTURE_2D, Format::RGBA8) {}
    Texture(GLenum target, Format format);
    ~Texture();

    Texture(const Texture& other) = delete;
    Texture& operator=(const Texture& other) = delete;

    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    GLuint GetID() const { return m_id; }
    GLenum GetTarget() const { return m_target; }

    void Resize(GLsizei width, GLsizei height);

private:
    GLenum m_target;
    Format m_format;
    GLsizei m_width{0}, m_height{0};
    GLuint m_id{0};
};

}  // namespace glab::rendering
