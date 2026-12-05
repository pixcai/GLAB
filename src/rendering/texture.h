#pragma once

#include "common.h"
#include "resource.h"

#include <filesystem>
#include <unordered_map>

#include <glad/gl.h>

namespace glab::rendering {

struct TextureAsset : Asset {
    std::unordered_map<GLenum, std::filesystem::path> stages;
};

struct TextureLibrary : ResourceLibrary<Texture, TextureAsset> {};

struct Texture : TextureLibrary::Resource {
    enum class Format {
        RGBA8,
        Depth24,
    };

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

using TextureID = Texture::id_type;
using TextureHandle = TextureLibrary::ResourceHandle;

}  // namespace glab::rendering
