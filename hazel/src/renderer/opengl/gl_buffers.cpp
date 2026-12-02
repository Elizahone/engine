#include "hzpch.hpp"
#include "Hazel/renderer/gl_buffers.hpp"

#include <cstdint>
#include <glad/glad.h>
#include <initializer_list>
#include <memory>
#include <stdint.h>
#include <assert.h>
#include <string>
#include <vector>


namespace hazel {

    IndexBuffer::IndexBuffer(uint32_t *indices, uint32_t count) : m_count(count){
        glGenBuffers(1, &m_ID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(uint32_t), indices, GL_STATIC_DRAW);
    }
    IndexBuffer::~IndexBuffer() {
        glDeleteBuffers(1, &m_ID);
    }

    void IndexBuffer::bind() const {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
    }
    void IndexBuffer::unbind() const {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    static uint32_t shaderDataTypeSize(ShaderDataType type) {
        switch(type) {
            case ShaderDataType::Float:     return 4;
            case ShaderDataType::Float2:    return 4 * 2;
            case ShaderDataType::Float3:    return 4 * 3;
            case ShaderDataType::Float4:    return 4 * 4;
            case ShaderDataType::Mat3:      return 4 * 3 * 3;
            case ShaderDataType::Mat4:      return 4 * 4 * 4;
            case ShaderDataType::Int:       return 4;
            case ShaderDataType::Int2:      return 4 * 2;
            case ShaderDataType::Int3:      return 4 * 3;
            case ShaderDataType::Int4:      return 4 * 4;
            case ShaderDataType::Bool:      return 1;
            case ShaderDataType::None:      return 0;
        }
        return 0;
    }


    BufferElement::BufferElement() {}
    BufferElement::BufferElement(ShaderDataType type, const std::string &name, bool normalized)
        : name(name), type(type), size(shaderDataTypeSize(type)), offset(0), normalized(normalized) {}

    uint32_t BufferElement::getComponentCount() const {
        switch(type) {
            case ShaderDataType::Float:     return 1;
            case ShaderDataType::Float2:    return 2;
            case ShaderDataType::Float3:    return 3;
            case ShaderDataType::Float4:    return 4;
            case ShaderDataType::Mat3:      return 3 * 3;
            case ShaderDataType::Mat4:      return 4 * 4;
            case ShaderDataType::Int:       return 1;
            case ShaderDataType::Int2:      return 2;
            case ShaderDataType::Int3:      return 3;
            case ShaderDataType::Int4:      return 4;
            case ShaderDataType::Bool:      return 1;
            case ShaderDataType::None:      return 0;
        }
        return 0;
    }
    unsigned int BufferElement::baseType() const {
        switch(type) {
            case ShaderDataType::Float:
            case ShaderDataType::Float2:
            case ShaderDataType::Float3:
            case ShaderDataType::Float4:
            case ShaderDataType::Mat3:
            case ShaderDataType::Mat4: return GL_FLOAT;
            case ShaderDataType::Int:
            case ShaderDataType::Int2:
            case ShaderDataType::Int3:
            case ShaderDataType::Int4: return GL_INT;
            case ShaderDataType::Bool: return GL_BOOL;
            case ShaderDataType::None: return 0;
        }
        return 0;
    }


    BufferLayout::BufferLayout(const std::initializer_list<BufferElement>& elements) : m_elements(elements) {
        calculateOffsetAndStride();
    }


    void BufferLayout::calculateOffsetAndStride() {
        uint32_t offset = 0;
        m_stride = 0;
        for (auto& element: m_elements) {
            element.offset = offset;
            offset += element.size;
            m_stride += element.size;
        }
    }


    VertexBuffer::VertexBuffer(float *vertices, uint32_t size) {
        glGenBuffers(1, &m_ID);
        glBindBuffer(GL_ARRAY_BUFFER, m_ID);
        glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
    }
    VertexBuffer::~VertexBuffer() { glDeleteBuffers(1, &m_ID); }
    void VertexBuffer::bind() const { glBindBuffer(GL_ARRAY_BUFFER, m_ID); }
    void VertexBuffer::unbind() const { glBindBuffer(GL_ARRAY_BUFFER, 0); }

    const BufferLayout& VertexBuffer::getLayout() const { return m_layout; }

    void VertexBuffer::setLayout(const BufferLayout layout) { m_layout = layout; }

    VertexArray::VertexArray() { glGenVertexArrays(1, &m_ID); }
    VertexArray::~VertexArray() { glDeleteVertexArrays(1, &m_ID); }
    void VertexArray::bind() const { glBindVertexArray(m_ID); }
    void VertexArray::unbind() const { glBindVertexArray(0); }

    void VertexArray::addVertexBuffer(const std::shared_ptr<VertexBuffer>& vertexBuffer) {
        glBindVertexArray(m_ID);
        vertexBuffer->bind();
        const auto& layout = vertexBuffer->getLayout();
        uint32_t stride = layout.getStride();
        for (const auto& element: layout) {
            glEnableVertexAttribArray(m_location_index);
            glVertexAttribPointer(m_location_index,
                    element.getComponentCount(),
                    element.baseType(),
                    element.normalized,
                    stride,
                    (const void*) (unsigned long long)element.offset);
            m_location_index++;
        }
        m_vertexBuffers.push_back(vertexBuffer);
    }

    void VertexArray::setIndexBuffer(const std::shared_ptr<IndexBuffer>& indexBuffer) {
        glBindVertexArray(m_ID);
        indexBuffer->bind();
        m_indexBuffer = indexBuffer;
    }

}
