#include "Hazel/renderer/renderer.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <memory>
#include <glad/glad.h>

namespace hazel {

    Renderer::API Renderer::s_API = Renderer::API::OpenGL;
    glm::mat4 Renderer::s_view_projection = glm::mat4(1.0);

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
        virtual void drawIndexedImpl(Ref<VertexArray>& vao) override {
            vao->bind();
            glDrawElements(GL_TRIANGLES, vao->getIndexBuffer()->getCount(), GL_UNSIGNED_INT, nullptr);
        }

        virtual void submitImpl(Shader& shader, Ref<VertexArray>& vao, const glm::mat4& model) override {
            shader.use();
            shader.setMat4("view_projection", glm::value_ptr(Renderer::s_view_projection));
            shader.setMat4("model", glm::value_ptr(model));
            this->drawIndexed(vao);
        }

        virtual void setViewportImpl(int x, int y, int width, int height) override {
            glViewport(x, y, width, height);
        }

        virtual void setBlendImpl(bool enable) override {
            if (enable) glEnable(GL_BLEND);
            else glDisable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }
    };

    Scope<Renderer> Renderer::s_Impl = std::make_unique<OpenGLRenderer>();
}
