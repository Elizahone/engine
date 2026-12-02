#pragma once

#include <string>

namespace hazel {

    class Shader
    {
    public:
        unsigned int ID;
        /*
         * @para vertexPath: vertex shader source file
         * @para fragmentPath: fragment shader source file
         */
        Shader(const char* vertexPath, const char* fragmentPath);

        Shader(const char* vertexPath, const char* fragmentPath, const char* geometryPath);
        void use();
        // void setUniform_Bool (const std::string& name,  bool value) const;
        // void setUniform_Int  (const std::string& name,   int value) const;
        // void setUniform_Float(const std::string& name, float value) const;

        void setUniform(const std::string& name, float value) const;
        void setUniform(const std::string& name, int value) const;
        void setUniform(const std::string& name, bool value) const;

        void setMat4(const std::string& name, const float* mat4) const;

        void setVec2(const std::string& name, const float* vec2) const;
        void setVec3(const std::string& name, const float* vec3) const;
    };

}
