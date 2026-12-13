#include "opengl_texture.hpp"
#include "Hazel/renderer/texture.hpp"
#include "Hazel/core/logger.hpp"
#include <glad/glad.h>
#include <memory>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace hazel {

    Ref<Texture2D> Texture2D::Create(const std::string &path) {
        return std::make_shared<OpenGLTexture2D>(path);
    }

    OpenGLTexture2D::OpenGLTexture2D(const std::string& path): m_path(path) {
        int width, height, channels;
        stbi_set_flip_vertically_on_load(1);
        stbi_uc* data = nullptr;
        data = stbi_load(path.c_str(), &width, &height, &channels, 0);
        if (data) {
            m_isLoaded = true;
            m_width = width;
            m_height = height;
            if (channels == 4) {
                m_internal_format = GL_RGBA8;
                m_data_format = GL_RGBA;
            } else if (channels == 3) {
                m_internal_format = GL_RGB8;
                m_data_format = GL_RGB;
            }

            HZ_CORE_INFO("Load texure at path {0}, with {1} channels", path, channels);

            glGenTextures(1, &m_ID);
            glBindTexture(GL_TEXTURE_2D, m_ID);
            glTexImage2D(GL_TEXTURE_2D, 0, m_internal_format, m_width, m_height, 0, m_data_format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, m_internal_format == GL_RGBA ? GL_CLAMP_TO_EDGE : GL_REPEAT); // for this tutorial: use GL_CLAMP_TO_EDGE to prevent semi-transparent borders. Due to interpolation it takes texels from next repeat 
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, m_internal_format == GL_RGBA ? GL_CLAMP_TO_EDGE : GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            stbi_image_free(data);
        } else {
            HZ_CORE_ERROR("Texture failed to load at path: {0}", path);
        }
    }

    uint32_t OpenGLTexture2D::getWidth() const {
        return m_width;
    }

    uint32_t OpenGLTexture2D::getHeight() const {
        return m_height;
    }

    void OpenGLTexture2D::bind(uint32_t slot) const {

        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, m_ID);
    }

    OpenGLTexture2D::~OpenGLTexture2D() {
        glDeleteTextures(1, &m_ID);
    }

}
