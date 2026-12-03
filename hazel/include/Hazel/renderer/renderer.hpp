#pragma once

#include "../core/core.hpp"
#include <glm/glm.hpp>
#include "gl_buffers.hpp"
#include <memory>

namespace hazel {

    class HZ_API Renderer {
    public:
        enum class API { None = 0, OpenGL };

    public:
        static void clear() {
            s_Impl->clearImpl();
        }
        static void setClearColor(const glm::vec4& color) {
            s_Impl->setClearColorImpl(color);
        }

        static void drawIndexed(std::shared_ptr<VertexArray>& vao) {
            s_Impl->drawIndexedImpl(vao);
        }
        static void setViewport(int x, int y, int width, int height) {
            s_Impl->setViewportImpl(x, y, width, height);
        }

        inline static API getAPI() { return s_API; }

        static void beginScene() {}
        static void endScene() {}
        static void submit(std::shared_ptr<VertexArray>& vao) {
            s_Impl->submitImpl(vao);
        }

    protected:
        virtual void clearImpl() = 0;
        virtual void setClearColorImpl(const glm::vec4& color) = 0;
        virtual void drawIndexedImpl(std::shared_ptr<VertexArray>& vao) = 0;
        virtual void submitImpl(std::shared_ptr<VertexArray>& vao) = 0;
        virtual void setViewportImpl(int x, int y, int width, int height) = 0;
    private:
        static API s_API;
        static std::unique_ptr<Renderer> s_Impl;
    };


}
