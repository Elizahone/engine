#include "Hazel/core/application.hpp"
#include "Hazel/layer/imgui_layer.hpp"
#include "Hazel/layer/layer.hpp"
#include "Hazel/core/logger.hpp"
#include "Hazel/events/application_event.hpp"
#include "Hazel/events/event.hpp"
#include "Hazel/Hazel.hpp"
#include "Hazel/renderer/orthographic_camera.hpp"
#include "Hazel/renderer/renderer.hpp"
#include <chrono>
#include <memory>

namespace hazel {

    Application* Application::s_instance = nullptr;

    Application::Application() {

        HZ_CORE_ASSERT(!Application::s_instance, "Application already exists!");
        s_instance = this;

        m_window = Scope<Window>(Window::Create());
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

        std::chrono::steady_clock::time_point last_time = std::chrono::steady_clock::now();

        while (m_running) {
            // tickDeltaTime
            auto current_time = std::chrono::steady_clock::now();
            m_delta_time = std::chrono::duration<float>(current_time - last_time).count();
            last_time = current_time;

            for (Layer* layer: m_layer_stack) {
                layer->onUpdate(m_delta_time);
            }

            m_imgui_layer->begin();
            for (Layer* layer: m_layer_stack) {
                layer->onImGuiRender();
            }
            m_imgui_layer->end();

            m_window->onUpdate();
        }
    }

    void Application::onEvent(Event& e) {

        for (auto it = m_layer_stack.end(); it != m_layer_stack.begin(); ) {
            (*--it)->onEvent(e);
            if (e.handled) {
                break;
            }
        }
        EventDispatcher dispatcher(e);
        dispatcher.dispatch<WindowCloseEvent>(std::bind(&Application::onWindowClose, this, std::placeholders::_1));

    }

    bool Application::onWindowClose(WindowCloseEvent& event) {
        m_running = false;
        return true;
    }


    Application::~Application() {
    }

}
