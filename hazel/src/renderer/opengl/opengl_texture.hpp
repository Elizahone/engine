#include "Hazel/renderer/texture.hpp"
#include <cstdint>
#include <string>


namespace hazel {

    class OpenGLTexture2D : public Texture2D {
    public:
        OpenGLTexture2D(const std::string& path);
        virtual uint32_t getWidth() const override;
        virtual uint32_t getHeight() const override;

        virtual void bind(uint32_t slot = 0) const override;
        virtual ~OpenGLTexture2D();
    private:
        std::string m_path;
        uint32_t m_width;
        uint32_t m_height;
        uint32_t m_ID;
        bool m_isLoaded = false;
        GLenum m_internal_format = 0, m_data_format = 0;
    };

}
