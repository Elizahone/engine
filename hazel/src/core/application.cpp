#include "Hazel/core/application.hpp"
#include "Hazel/layer/imgui_layer.hpp"
#include "Hazel/layer/layer.hpp"
#include "Hazel/core/logger.hpp"
#include "Hazel/events/application_event.hpp"
#include "Hazel/events/event.hpp"
#include "Hazel/Hazel.hpp"
#include "Hazel/renderer/gl_buffers.hpp"
#include "Hazel/renderer/orthographic_camera.hpp"
#include "Hazel/renderer/shader.hpp"
#include "Hazel/renderer/renderer.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <memory>

namespace hazel {

    Application* Application::s_instance = nullptr;

    Application::Application() {

        HZ_CORE_ASSERT(!Application::s_instance, "Application already exists!");
        s_instance = this;

        m_window = std::unique_ptr<Window>(Window::Create());
        // 投影范围在 run() 里每帧按实际窗口宽高比更新，这里只做初始化
        camera = OrthographicCamera(-1.0f, 1.0f, -1.0f, 1.0f);
        m_window->setEventCallback(std::bind(&Application::onEvent, this, std::placeholders::_1));
        m_imgui_layer = new ImGuiLayer();
        this->pushLayer(m_imgui_layer);
    }

    void Application::pushLayer(Layer* layer) {
        m_layer_stack.pushLayer(layer);
        layer->onAttach();
    }
    void Application::pushOverlay(Layer* overlay) {
        m_layer_stack.pushOverlay(overlay);
        overlay->onAttach();
    }


    void Application::run() {

        float position[] = {
             0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
            -0.5f,  0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
            -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
             0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
        };
        uint32_t indices[] = { 0, 1, 2, 0, 2, 3 };

        Shader shader("./minimal.vert", "./minimal.frag");
        auto vao = std::make_shared<VertexArray>();
        auto vbo = std::make_shared<VertexBuffer>(position, sizeof(position));
        vbo->setLayout({
            { ShaderDataType::Float3, "position" },
            { ShaderDataType::Float3, "color" },
        });
        vao->addVertexBuffer(vbo);
        auto ibo = std::make_shared<IndexBuffer>(indices, 6);
        vao->setIndexBuffer(ibo);

        while (m_running) {
            Renderer::setClearColor({ 0.1, 0.1, 0.1, 1.0 });
            Renderer::clear();


            shader.use();
            shader.setMat4("projection", glm::value_ptr(camera.getProjection()));
            shader.setMat4("view", glm::value_ptr(camera.getView()));
            shader.setMat4("model", glm::value_ptr(glm::mat4(1.0)));
            Renderer::beginScene();
            Renderer::submit(vao);

            Renderer::endScene();


            m_imgui_layer->onUpdate();

            for (Layer* layer: m_layer_stack) {
                layer->onUpdate();
            }

            m_window->onUpdate();
        }
    }

    void Application::onEvent(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.dispatch<WindowCloseEvent>(std::bind(&Application::onWindowClose, this, std::placeholders::_1));
        dispatcher.dispatch<WindowResizeEvent>(std::bind(&Application::onWindowResize, this, std::placeholders::_1));

        for (auto it = m_layer_stack.end(); it != m_layer_stack.begin(); ) {
            (*--it)->onEvent(e);
            if (e.handled) {
                break;
            }
        }
    }

    bool Application::onWindowClose(WindowCloseEvent& event) {
        m_running = false;
        return true;
    }

    bool Application::onWindowResize(WindowResizeEvent& event) {
        if (m_window->getHeight() > 0) {
            float aspect = (float)m_window->getWidth() / (float)m_window->getHeight();
            camera.setProjection(-aspect, aspect, -1.0f, 1.0f);
        }
        // NOTE: May be create a sperate event for framebuffer?
        Renderer::setViewport(0, 0, m_window->getFramebufferWidth(), m_window->getFramebufferHeight());
        return true;
    }

    Application::~Application() {
    }

}
