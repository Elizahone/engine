#pragma once
#include <cstdint>
#include <initializer_list>
#include <memory>
#include <stdint.h>
#include <assert.h>
#include <string>
#include <vector>
#include "../core/core.hpp"

namespace hazel {


class HZ_API IndexBuffer {
    public:
        IndexBuffer(uint32_t *indices, uint32_t count);
        ~IndexBuffer();

        void bind() const;
        void unbind() const;

        uint32_t getCount() const {
            return m_count;
        }
    private:
        uint32_t m_ID;
        uint32_t m_count;
};

enum class HZ_API ShaderDataType {
    None = 0,
    Float, Float2, Float3, Float4,
    Mat3, Mat4,
    Int, Int2, Int3, Int4, Bool,
};

struct HZ_API BufferElement {
    std::string name;
    ShaderDataType type;
    uint32_t size;

    uint32_t offset;
    bool normalized;

    BufferElement();
    BufferElement(ShaderDataType type, const std::string &name, bool normalized = false);

    uint32_t getComponentCount() const;
    unsigned int baseType() const;

};

class HZ_API BufferLayout {
    public:
        BufferLayout() {}
        BufferLayout(const std::initializer_list<BufferElement>& elements);

        inline uint32_t getStride() const { return m_stride; }
        inline const std::vector<BufferElement>& getElements() const { return m_elements; }

        inline std::vector<BufferElement>::iterator        begin() { return m_elements.begin(); }
        inline std::vector<BufferElement>::iterator        end() { return m_elements.end(); }
        inline std::vector<BufferElement>::const_iterator  begin() const { return m_elements.begin(); }
        inline std::vector<BufferElement>::const_iterator  end() const { return m_elements.end(); }

    private:
        std::vector<BufferElement> m_elements;
        uint32_t m_stride;

        void calculateOffsetAndStride();
};


class HZ_API VertexBuffer {
    public:
        VertexBuffer(float *vertices, uint32_t size);
        ~VertexBuffer();
        void bind() const;
        void unbind() const;

        const BufferLayout& getLayout() const;

        void setLayout(const BufferLayout layout);

    private:
        uint32_t m_ID;
        BufferLayout m_layout;
};

class HZ_API VertexArray {
    public:
        VertexArray();
        ~VertexArray();
        void bind() const;
        void unbind() const;

        void addVertexBuffer(const Ref<VertexBuffer>& vertexBuffer);

        void setIndexBuffer(const Ref<IndexBuffer>& indexBuffer);

        const Ref<IndexBuffer>& getIndexBuffer() const {
            return m_indexBuffer;
        }

    private:
        uint32_t m_ID;
        std::vector<Ref<VertexBuffer>> m_vertexBuffers;
        Ref<IndexBuffer> m_indexBuffer;
        uint32_t m_location_index = 0;
};

}
