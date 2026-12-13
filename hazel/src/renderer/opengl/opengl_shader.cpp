#include "hzpch.hpp"
#include "opengl_shader.hpp"
#include <glad/glad.h>

#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <fstream>

namespace hazel {

    Ref<Shader> Shader::Create(const char *vertexPath, const char *fragmentPath) {
        return std::make_unique<OpenGLShader>(vertexPath, fragmentPath);
    }

    OpenGLShader::OpenGLShader(const char* vertexPath, const char* fragmentPath) {

        std::string vertexSource;
        std::string fragmentSource;
        std::ifstream vShaderFile;
        std::ifstream fShaderFile;
        vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try {
            vShaderFile.open(vertexPath);
            fShaderFile.open(fragmentPath);
            std::stringstream vShaderStream, fShaderStream;
            vShaderStream << vShaderFile.rdbuf();
            fShaderStream << fShaderFile.rdbuf();

            vShaderFile.close();
            fShaderFile.close();
            vertexSource = vShaderStream.str();
            fragmentSource = fShaderStream.str();

        } catch(const std::ifstream::failure& e) {
            std::cout << "ERROR::SHADER::FILE NOT SUCCESFULLY READ" << std::endl;
            exit(1);
        }

        const char* vShaderCode = vertexSource.c_str();
        const char* fShaderCode = fragmentSource.c_str();
        unsigned int vertexID, fragmentID;
        int sucess;
        char infoLog[512];

        vertexID = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexID, 1, &vShaderCode, NULL);
        glCompileShader(vertexID);
        glGetShaderiv(vertexID, GL_COMPILE_STATUS, &sucess);
        if (!sucess) {
            glGetShaderInfoLog(vertexID, sizeof(infoLog), NULL, infoLog);
            std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
        }


        fragmentID = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentID, 1, &fShaderCode, NULL);
        glCompileShader(fragmentID);
        glGetShaderiv(fragmentID, GL_COMPILE_STATUS, &sucess);
        if (!sucess) {
            glGetShaderInfoLog(fragmentID, sizeof(infoLog), NULL, infoLog);
            std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
        }


        this->m_ID = glCreateProgram();
        glAttachShader(this->m_ID, vertexID);
        glAttachShader(this->m_ID, fragmentID);
        glLinkProgram(this->m_ID);
        glGetProgramiv(this->m_ID, GL_LINK_STATUS, &sucess);
        if (!sucess) {
            glGetProgramInfoLog(this->m_ID, sizeof(infoLog), NULL, infoLog);
            std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
        }
        glDeleteShader(vertexID);
        glDeleteShader(fragmentID);
    }


    void OpenGLShader::use() const {
        glUseProgram(this->m_ID);
    }
    // void setUniform_Bool (const std::string& name,  bool value) const;
    // void setUniform_Int  (const std::string& name,   int value) const;
    // void setUniform_Float(const std::string& name, float value) const;

    void OpenGLShader::setUniform(const std::string& name, float value) const {
        glUniform1f(glGetUniformLocation(this->m_ID, name.c_str()), value);
    }
    void OpenGLShader::setUniform(const std::string& name, int value) const {
        glUniform1i(glGetUniformLocation(this->m_ID, name.c_str()), value);
    }
    void OpenGLShader::setUniform(const std::string& name, bool value) const {
        glUniform1i(glGetUniformLocation(this->m_ID, name.c_str()), (int)value);
    }

    void OpenGLShader::setMat4(const std::string& name, const float* mat4) const {
        glUniformMatrix4fv(glGetUniformLocation(m_ID, name.c_str()), 1, GL_FALSE, mat4);
    }

    void OpenGLShader::setVec2(const std::string& name, const float* vec2) const {
        glUniform2fv(glGetUniformLocation(this->m_ID, name.c_str()), 1, vec2);
    }
    void OpenGLShader::setVec3(const std::string& name, const float* vec3) const {
        glUniform3fv(glGetUniformLocation(this->m_ID, name.c_str()), 1, vec3);
    }

}
