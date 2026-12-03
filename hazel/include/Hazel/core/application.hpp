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
    bool onWindowResize(WindowResizeEvent& event);
private:
    std::unique_ptr<Window> m_window;
    ImGuiLayer* m_imgui_layer;
    bool m_running = true;
    LayerStack m_layer_stack;

    static Application* s_instance;

    OrthographicCamera camera;
};

Application* CreateApplication();

}

#endif
