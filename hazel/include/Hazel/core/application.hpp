#ifndef HAZEL_INCLUDE_HAZEL_CORE_APPLICATION_HPP
#define  HAZEL_INCLUDE_HAZEL_CORE_APPLICATION_HPP

#include "../layer/layer.hpp"
#include "Hazel/events/application_event.hpp"
#include "core.hpp"
#include <memory>
#include "../window/window.hpp"
#include "../events/event.hpp"
#include "../layer/layer_stack.hpp"
#include "../layer/imgui_layer.hpp"
#include "../renderer/orthographic_camera.hpp"
#include <chrono>


namespace hazel {

class HZ_API Application {
public:
    Application();
    virtual void run();
    virtual ~Application();
    void onEvent(Event& e);
    void pushLayer(Layer* layer);
    void pushOverlay(Layer* overlay);

    const Window& getWindow() const { return *m_window; }
    static Application& getInstance() { return *s_instance; }


private:
    bool onWindowClose(WindowCloseEvent& event);
protected:
    Scope<Window> m_window;
    ImGuiLayer* m_imgui_layer;
    LayerStack m_layer_stack;
    bool m_running = true;
    OrthographicCamera camera;
private:
    static Application* s_instance;
    float m_delta_time {0.0};
};

Application* CreateApplication();

}

#endif
