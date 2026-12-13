#include "Hazel/renderer/texture.hpp"
#include "glm/ext/matrix_transform.hpp"
#include <Hazel/Hazel.hpp>
#include <Hazel/core/entry_point.hpp>
#include <Hazel/layer/imgui_layer.hpp>
#include <imgui.h>
#include <memory>

class ExampleLayer : public hazel::Layer {
public:
    ExampleLayer() : m_camera(-1, 1, -1, 1) {
        hazel::Renderer::setBlend(true);
        float position[] = {
             0.5f,  0.5f, 0.0f, 1.0f, 1.0f,
            -0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
            -0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
             0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
        };
        uint32_t indices[] = { 0, 1, 2, 0, 2, 3 };

        m_shader = hazel::Shader::Create("./minimal.vert", "./minimal.frag");
        m_vao = std::make_shared<hazel::VertexArray>();
        auto vbo = std::make_shared<hazel::VertexBuffer>(position, sizeof(position));
        vbo->setLayout({
            { hazel::ShaderDataType::Float3, "position" },
            { hazel::ShaderDataType::Float2, "texCoord" },
        });
        m_vao->addVertexBuffer(vbo);
        auto ibo = std::make_shared<hazel::IndexBuffer>(indices, 6);
        m_vao->setIndexBuffer(ibo);

        m_tex = hazel::Texture2D::Create("./awesomeface.png");
    }

    void onUpdate(float delta_time) override {

        hazel::Renderer::setClearColor({ 0.1, 0.1, 0.1, 1.0 });
        hazel::Renderer::clear();


        m_shader->use();
        hazel::Renderer::beginScene(m_camera);
        for (int i = 0; i < 3; i++) {
            glm::mat4 transform = glm::mat4(1.0);
            transform = glm::translate(transform, glm::vec3(0.5 * (i - 1), 0, 0));
            transform = glm::scale(transform, glm::vec3(0.2, 0.2, 0.2));
            hazel::Renderer::submit(*m_shader, m_vao, transform);
        }

        hazel::Renderer::endScene();
    }

    virtual void onEvent(hazel::Event& event) override {
        hazel::EventDispatcher dispatcher(event);
        dispatcher.dispatch<hazel::WindowResizeEvent>(std::bind(&ExampleLayer::onWindowResize, this, std::placeholders::_1));
        dispatcher.dispatch<hazel::KeyPressedEvent>(std::bind(&ExampleLayer::onKeyPressed, this, std::placeholders::_1));
    }

    virtual void onImGuiRender() override {
    }

private:
    bool onWindowClose(hazel::WindowCloseEvent& event) {
        return true;
    }
    bool onKeyPressed(hazel::KeyPressedEvent& event) {
        if (event.getKeycode() == HZ_KEY_A) {
            m_camera.setPosition(m_camera.getPosition() + glm::vec3(0.1, 0, 0));
        }
        else if (event.getKeycode() == HZ_KEY_D)
            m_camera.setPosition(m_camera.getPosition() + glm::vec3(-0.1, 0, 0));
        else if (event.getKeycode() == HZ_KEY_W)
            m_camera.setPosition(m_camera.getPosition() + glm::vec3(0, -0.1, 0));
        else if (event.getKeycode() == HZ_KEY_S)
            m_camera.setPosition(m_camera.getPosition() + glm::vec3(0, 0.1, 0));
        else if (event.getKeycode() == HZ_KEY_R)
            m_camera.setRotation(m_camera.getRotation() + 5.0f);
        else if (event.getKeycode() == HZ_KEY_T)
            m_camera.setRotation(m_camera.getRotation() - 5.0f);
        return false;
    }

    bool onWindowResize(hazel::WindowResizeEvent& event) {
        const hazel::Window& window = hazel::Application::getInstance().getWindow();
        if (window.getHeight() > 0) {
            float aspect = (float)window.getWidth() / (float)window.getHeight();
            m_camera.setProjection(-aspect, aspect, -1.0f, 1.0f);
        }
        // NOTE: May be create a sperate event for framebuffer?
        hazel::Renderer::setViewport(0, 0, window.getFramebufferWidth(), window.getFramebufferHeight());
        return false;
    }

private:
    hazel::OrthographicCamera m_camera;
    hazel::Ref<hazel::Shader> m_shader;
    hazel::Ref<hazel::VertexArray> m_vao;
    hazel::Ref<hazel::Texture2D> m_tex;
};

class SandBox : public hazel::Application {
public:
    SandBox() {
        pushLayer(new ExampleLayer());
    }
    ~SandBox() {}

};

extern hazel::Application* hazel::CreateApplication() {
    return new SandBox();
}
