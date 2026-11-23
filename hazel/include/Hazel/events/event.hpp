#ifndef HAZEL_INCLUDE_HAZEL_EVENTS_EVENT_HPP
#define HAZEL_INCLUDE_HAZEL_EVENTS_EVENT_HPP
#include "../core/core.hpp"
#include <functional>
#include <string>

namespace hazel {

    enum class EventType {
        None = 0,
        WindowClose, WindowResize, WindowFocus, WindowLostFocus, WindowMoved,
        AppTick, AppUpdate, AppRender,
        KeyPressed, KeyReleased,
        MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled,
    };

    enum EventCategory {
        None = 0,
        EventCategoryApplication    = (1 << 0),
        EventCategoryInput          = (1 << 1),
        EventCategoryKeyboard       = (1 << 2),
        EventCategoryMouse          = (1 << 3),
        EventCategoryMouseButton    = (1 << 4),
    };



    class HZ_API Event {
    public:
        virtual ~Event() = default;

        virtual EventType getEventType() const = 0;
        virtual const char* getName() const = 0;
        virtual int getCategoryFlags() const = 0;
        virtual std::string toString() const { return getName(); }

        inline bool isInCategory(EventCategory category) const {
            return getCategoryFlags() & category;
        }
        bool handled = false;
    };


#define EVENT_CLASS_TYPE(type) static EventType getStaticType() { return EventType::type; }\
    virtual EventType getEventType() const override { return getStaticType(); }\
    virtual const char* getName() const override { return #type; }

#define EVENT_CLASS_CATEGORY(category) virtual int getCategoryFlags() const override { return category; }

    class EventDispatcher {

        template<typename T>
        using EventFn = std::function<bool(T&)>;

    public:
        EventDispatcher(Event& e) : m_event(e) {}

        template<typename T>
        bool dispatch(EventFn<T> func) {
            if (m_event.getEventType() == T::getStaticType()) {
                m_event.handled = func(*(T*)&m_event);
                return true;
            }
            return false;
        }
    private:
        Event& m_event;
    };

    inline std::ostream& operator<<(std::ostream& os, const Event& e) {
        return os << e.toString();
    }


} // namespcae hazel


#endif
