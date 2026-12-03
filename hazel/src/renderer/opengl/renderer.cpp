#include "Hazel/renderer/renderer.hpp"
#include <memory>
#include <glad/glad.h>

namespace hazel {

    Renderer::API Renderer::s_API = Renderer::API::OpenGL;

    class OpenGLRenderer: public Renderer {
    public:
        OpenGLRenderer() = default;

    protected:
        virtual void clearImpl() override {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }
        virtual void setClearColorImpl(const glm::vec4& color) override {
            glClearColor(color.r, color.g, color.b, color.a);
        }
        virtual void drawIndexedImpl(std::shared_ptr<VertexArray>& vao) override {
            vao->bind();
            glDrawElements(GL_TRIANGLES, vao->getIndexBuffer()->getCount(), GL_UNSIGNED_INT, nullptr);
        }

        virtual void submitImpl(std::shared_ptr<VertexArray>& vao) override {
            this->drawIndexed(vao);
        }

        virtual void setViewportImpl(int x, int y, int width, int height) {
            glViewport(x, y, width, height);
        }
    };

    std::unique_ptr<Renderer> Renderer::s_Impl = std::make_unique<OpenGLRenderer>();
}
