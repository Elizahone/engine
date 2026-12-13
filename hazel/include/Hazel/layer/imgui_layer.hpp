#ifndef HAZEL_INCLUDE_HAZEL_LAYER_IMGUI_LAYER_HPP
#define HAZEL_INCLUDE_HAZEL_LAYER_IMGUI_LAYER_HPP

#include "../core/core.hpp"
#include "layer.hpp"



namespace hazel {

class HZ_API ImGuiLayer : public Layer {
public:
    ImGuiLayer();
    ~ImGuiLayer();

    virtual void onAttach() override;
    virtual void onDetach() override;
    virtual void onImGuiRender() override;

    void begin();
    void end();

};

}



#endif
