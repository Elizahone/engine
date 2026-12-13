#include "Hazel/renderer/shader.hpp"

namespace hazel {

    class OpenGLShader: public Shader {
        unsigned int m_ID;
    public:

        OpenGLShader(const char* vertexPath, const char* fragmentPath);


        virtual void use() const override;
        // void setUniform_Bool (const std::string& name,  bool value) const;
        // void setUniform_Int  (const std::string& name,   int value) const;
        // void setUniform_Float(const std::string& name, float value) const;

        virtual void setUniform(const std::string& name, float value) const override;
        virtual void setUniform(const std::string& name, int value) const override;
        virtual void setUniform(const std::string& name, bool value) const override;

        virtual void setMat4(const std::string& name, const float* mat4) const override;

        virtual void setVec2(const std::string& name, const float* vec2) const override;
        virtual void setVec3(const std::string& name, const float* vec3) const override;
    };

}
