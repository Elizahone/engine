#ifndef HAZEL_SRC_PLATFORM_LINUX_WINDOW_HPP
#define HAZEL_SRC_PLATFORM_LINUX_WINDOW_HPP

#include "Hazel/window/window.hpp"
#include <GLFW/glfw3.h>


namespace hazel {


class UXWindow : public Window {

public:
    UXWindow(const WindowProp& props);
    virtual ~UXWindow();
    void onUpdate() override;
    unsigned int getWidth() const override;
    unsigned int getHeight() const override;
    void* getNativeWindow() const override;
    void setVSync(bool enabled) override;
    void setEventCallback(const EventCallbackFn& callback) override;
    bool isVSync() const override;
private:
    void init(const WindowProp& props);
    void destroy();
private:
    GLFWwindow* m_window = nullptr;
    struct WindowData {
        std::string title;
        unsigned int width;
        unsigned int height;
        bool VSync;
        EventCallbackFn callback;
    };
    WindowData m_window_data;
};


}


#endif
