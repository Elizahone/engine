#include "Hazel/core/application.hpp"
#include "Hazel/layer/imgui_layer.hpp"
#include "Hazel/layer/layer.hpp"
#include "Hazel/core/logger.hpp"
#include "Hazel/events/application_event.hpp"
#include "Hazel/events/event.hpp"
#include "Hazel/core/input.hpp"
#include "Hazel/Hazel.hpp"
#include <memory>

namespace hazel {

    Application* Application::s_instance = nullptr;

    Application::Application() {

        HZ_CORE_ASSERT(!Application::s_instance, "Application already exists!");
        s_instance = this;

        m_window = std::unique_ptr<Window>(Window::Create());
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
        while (m_running) {
            glClearColor(1.0, 1.0, 0.0, 1.0);
            glClear(GL_COLOR_BUFFER_BIT);
            glViewport(0, 0, this->getWindow().getWidth(), this->getWindow().getHeight());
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


    Application::~Application() {
    }

}
