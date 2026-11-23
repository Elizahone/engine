#ifndef HAZEL_INCLUDE_HAZEL_EVENTS_KEY_EVENT_HPP
#define HAZEL_INCLUDE_HAZEL_EVENTS_KEY_EVENT_HPP

#include "event.hpp"
#include "../core/core.hpp"
#include <sstream>



namespace hazel {

class HZ_API KeyEvent : public Event {
public:
    inline int getKeycode() const { return m_keycode; }
    EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryKeyboard)
protected:
    KeyEvent(int keycode) : m_keycode(keycode) {}

    int m_keycode;
};


//    KeyPressed, KeyReleased,
class HZ_API KeyPressedEvent : public KeyEvent {
public:
    KeyPressedEvent(int keycode, int repeatCount)
        : KeyEvent(keycode), m_repeatCount(repeatCount) {}
    inline int getRepeatCount() const { return m_repeatCount; }

    std::string toString() const override {
        std::stringstream ss;
        ss << "KeyPressedEvent: " << m_keycode << " (" << m_repeatCount << " repeats)";
        return ss.str();
    }
    EVENT_CLASS_TYPE(KeyPressed)
private:
    int m_repeatCount;
};

class HZ_API KeyReleasedEvent : public KeyEvent {
public:
    KeyReleasedEvent(int keycode) : KeyEvent(keycode) {}
    std::string toString() const override {
        std::stringstream ss;
        ss << "KeyReleasedEvent: " << m_keycode;
        return ss.str();
    }
    EVENT_CLASS_TYPE(KeyReleased)
};

}

#endif
