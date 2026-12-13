#pragma once

#include "../core/core.hpp"
#include <cstdint>

namespace hazel {

    enum class ImageFormat {
        RGB8,
        RGBA8,
    };

    class HZ_API Texture2D {
    public:
        virtual ~Texture2D() {}
        virtual uint32_t getWidth() const = 0;
        virtual uint32_t getHeight() const = 0;

        virtual void bind(uint32_t slot = 0) const = 0;

        static Ref<Texture2D> Create(const std::string& path);

    };


}
