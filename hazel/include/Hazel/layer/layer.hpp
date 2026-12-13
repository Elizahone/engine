#ifndef HAZEL_INCLUDE_HAZEL_LAYER_LAYER_HPP
#define HAZEL_INCLUDE_HAZEL_LAYER_LAYER_HPP

#include "../core/core.hpp"
#include "../events/event.hpp"
#include <string>

namespace hazel {

class HZ_API Layer {
public:
    Layer(const std::string& name = "Layer");
    virtual ~Layer();

    virtual void onAttach() {}
    virtual void onDetach() {}
    virtual void onUpdate(float delta_time) {}
    virtual void onImGuiRender() {}
    virtual void onEvent(Event& event) {}

    const std::string& getName() const { return m_debug_name; }
private:
    std::string m_debug_name;
};


}




#endif
