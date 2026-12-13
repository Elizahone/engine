#pragma once

#include "../core/core.hpp"
#include <glm/glm.hpp>
#include "Hazel/renderer/orthographic_camera.hpp"
#include "gl_buffers.hpp"
#include "shader.hpp"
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

        static void drawIndexed(Ref<VertexArray>& vao) {
            s_Impl->drawIndexedImpl(vao);
        }
        static void setViewport(int x, int y, int width, int height) {
            s_Impl->setViewportImpl(x, y, width, height);
        }

        inline static API getAPI() { return s_API; }

        static void beginScene(const OrthographicCamera& camera) {
            s_view_projection = camera.getViewProjection();
        }
        static void endScene() {}
        static void submit(Shader& shader, Ref<VertexArray>& vao, const glm::mat4& model) {
            s_Impl->submitImpl(shader, vao, model);
        }
        static void setBlend(bool enable) {
            s_Impl->setBlendImpl(enable);
        }

    protected:
        virtual void clearImpl() = 0;
        virtual void setClearColorImpl(const glm::vec4& color) = 0;
        virtual void drawIndexedImpl(Ref<VertexArray>& vao) = 0;
        virtual void submitImpl(Shader& shader, Ref<VertexArray>& vao, const glm::mat4& model) = 0;
        virtual void setViewportImpl(int x, int y, int width, int height) = 0;
        virtual void setBlendImpl(bool enable) = 0;
        static glm::mat4 s_view_projection;
    private:
        static API s_API;
        static Scope<Renderer> s_Impl;
    };


}
