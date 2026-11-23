#ifndef HAZEL_INCLUDE_HAZEL_EVENTS_MOUSE_EVENT_HPP
#define  HAZEL_INCLUDE_HAZEL_EVENTS_MOUSE_EVENT_HPP


#include "event.hpp"
#include <sstream>

namespace hazel {

class HZ_API MouseMovedEvent : public Event {
public:
    MouseMovedEvent(float x, float y) : m_x(x), m_y(y) {}
    inline float getX() const { return m_x; }
    inline float getY() const { return m_y; }

    std::string toString() const override {
        std::stringstream ss;
        ss << "MouseMovedEvent: " << m_x << ", " << m_y;
        return ss.str();
    }
    EVENT_CLASS_TYPE(MouseMoved)
    EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput)

private:
    float m_x, m_y;
};

class HZ_API MouseScrolledEvent : public Event {
public:
    MouseScrolledEvent(float xOffset, float yOffset) : m_xOffset(xOffset), m_yOffset(yOffset) {}
    inline float getXOffset() const { return m_xOffset; }
    inline float getYOffset() const { return m_yOffset; }

    std::string toString() const override {
        std::stringstream ss;
        ss << "MouseScrolledEvent: " << m_xOffset << ", " << m_yOffset;
        return ss.str();
    }
    EVENT_CLASS_TYPE(MouseScrolled)
    EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput)
private:
    float m_xOffset, m_yOffset;
};

class HZ_API MouseButton : public Event {
public:
    inline int getButton() const { return m_button; }
    EVENT_CLASS_CATEGORY(EventCategoryMouseButton | EventCategoryInput | EventCategoryMouse)
protected:
    MouseButton(int button) : m_button(button) {}
    int m_button;
};

class HZ_API MouseButtonPressed : public MouseButton {
public:
    MouseButtonPressed(int button) : MouseButton(button) {}
    std::string toString() const override {
        std::stringstream ss;
        ss << "MouseButtonPressedEvent: " << m_button;
        return ss.str();
    }

    EVENT_CLASS_TYPE(MouseButtonPressed)
};


class HZ_API MouseButtonReleased: public MouseButton {
public:
    MouseButtonReleased(int button) : MouseButton(button) {}
    std::string toString() const override {
        std::stringstream ss;
        ss << "MouseButtonReleasedEvent: " << m_button;
        return ss.str();
    }

    EVENT_CLASS_TYPE(MouseButtonReleased)
};

}
#endif
