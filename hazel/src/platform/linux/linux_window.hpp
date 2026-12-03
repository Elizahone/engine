#ifndef HAZEL_SRC_PLATFORM_LINUX_WINDOW_HPP
#define HAZEL_SRC_PLATFORM_LINUX_WINDOW_HPP

#include "Hazel/window/window.hpp"
#include <GLFW/glfw3.h>


namespace hazel {


class UXWindow : public Window {

public:
    UXWindow(const WindowProp& props);
    virtual ~UXWindow();
    virtual void onUpdate() override;
    virtual unsigned int getWidth() const override;
    virtual unsigned int getHeight() const override;
    virtual unsigned int getFramebufferWidth() const override;
    virtual unsigned int getFramebufferHeight() const override;
    virtual void* getNativeWindow() const override;
    virtual void setVSync(bool enabled) override;
    virtual void setEventCallback(const EventCallbackFn& callback) override;
    virtual bool isVSync() const override;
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
