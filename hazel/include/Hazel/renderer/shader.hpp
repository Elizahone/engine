#pragma once

#include <string>
#include "../core/core.hpp"

namespace hazel {

    class HZ_API Shader
    {
    public:
        /*
         * @para vertexPath: vertex shader source file
         * @para fragmentPath: fragment shader source file
         */
        virtual ~Shader() {}
        virtual void use() const = 0;
        // void setUniform_Bool (const std::string& name,  bool value) const;
        // void setUniform_Int  (const std::string& name,   int value) const;
        // void setUniform_Float(const std::string& name, float value) const;

        virtual void setUniform(const std::string& name, float value) const = 0;
        virtual void setUniform(const std::string& name, int value) const = 0;
        virtual void setUniform(const std::string& name, bool value) const = 0;

        virtual void setMat4(const std::string& name, const float* mat4) const = 0;

        virtual void setVec2(const std::string& name, const float* vec2) const = 0;
        virtual void setVec3(const std::string& name, const float* vec3) const = 0;

        static Ref<Shader> Create(const char* vertexPath, const char* fragmentPath);
    };

}
