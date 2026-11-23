#ifndef HAZEL_INCLUDE_HAZEL_EVENTS_APPLICATION_EVENT_HPP
#define HAZEL_INCLUDE_HAZEL_EVENTS_APPLICATION_EVENT_HPP

#include "event.hpp"
#include <sstream>

namespace hazel {


    class HZ_API WindowResizeEvent final : public Event {
    public:
        WindowResizeEvent(unsigned int width, unsigned int height)
            : width(width), height(height) {}
        inline unsigned int getWidth() const { return width; }
        inline unsigned int getHeight() const { return height; }

        EVENT_CLASS_TYPE(WindowResize)
        EVENT_CLASS_CATEGORY(EventCategoryApplication)
        std::string toString() const override {
            std::stringstream ss;
            ss << "WindowResizeEvent: " << width << ", " << height;
            return ss.str();
        }
    private:
        unsigned int width, height;
    };

    class HZ_API WindowCloseEvent : public Event {
    public:
        WindowCloseEvent() {}
        EVENT_CLASS_TYPE(WindowClose)
        EVENT_CLASS_CATEGORY(EventCategoryApplication)
    };

    class HZ_API WindowFocusEvent : public Event {
    public:
        WindowFocusEvent() {}
        EVENT_CLASS_TYPE(WindowFocus)
        EVENT_CLASS_CATEGORY(EventCategoryApplication)
    };

    class HZ_API WindowLostFocusEvent : public Event {
    public:
        WindowLostFocusEvent() {}
        EVENT_CLASS_TYPE(WindowLostFocus)
        EVENT_CLASS_CATEGORY(EventCategoryApplication)
    };

    class HZ_API WindowMovedEvent : public Event {
    public:
        WindowMovedEvent() {}
        EVENT_CLASS_TYPE(WindowMoved)
        EVENT_CLASS_CATEGORY(EventCategoryApplication)
    };

    class HZ_API AppTickEvent : public Event {
    public:
        AppTickEvent() {}
        EVENT_CLASS_TYPE(AppTick)
        EVENT_CLASS_CATEGORY(EventCategoryApplication)
    };

    class HZ_API AppUpdateEvent : public Event {
    public:
        AppUpdateEvent() {}
        EVENT_CLASS_TYPE(AppUpdate)
        EVENT_CLASS_CATEGORY(EventCategoryApplication)
    };

    class HZ_API AppRenderEvent : public Event {
    public:
        AppRenderEvent() {}
        EVENT_CLASS_TYPE(AppRender)
        EVENT_CLASS_CATEGORY(EventCategoryApplication)
    };

}
#endif
