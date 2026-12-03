#ifndef HAZEL_INCLUDE_HAZEL_WINDOW_WINDOW_HPP
#define HAZEL_INCLUDE_HAZEL_WINDOW_WINDOW_HPP

#include "../core/core.hpp"
#include "../events/event.hpp"

namespace hazel {


    struct WindowProp {
        std::string title;
        unsigned int width;
        unsigned int height;

        WindowProp(const std::string& title = "Hazel Engine",
              unsigned int width = 1280,
              unsigned int height = 720
        ) : title(title), width(width), height(height) {}
    };

    class HZ_API Window {
    public:
        using EventCallbackFn = std::function<void(Event&)>;
        virtual ~Window() {}
        virtual void onUpdate() = 0;
        virtual unsigned int getWidth() const = 0;
        virtual unsigned int getHeight() const = 0;
        virtual unsigned int getFramebufferWidth() const = 0;
        virtual unsigned int getFramebufferHeight() const = 0;

        // 平台原生窗口句柄（例如 GLFWwindow*），用 void* 隐藏平台细节
        virtual void* getNativeWindow() const = 0;

        // window attributes
        virtual void setEventCallback(const EventCallbackFn& callback) = 0;
        virtual void setVSync(bool enabled) = 0;
        virtual bool isVSync() const = 0;

        static Window* Create(const WindowProp& props = WindowProp());
    };

}


#endif
