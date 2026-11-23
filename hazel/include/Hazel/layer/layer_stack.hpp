#ifndef HAZEL_INCLUDE_HAZEL_LAYER_LAYERSTACK_HPP
#define HAZEL_INCLUDE_HAZEL_LAYER_LAYERSTACK_HPP

#include "../core/core.hpp"
#include "layer.hpp"

namespace hazel {


class HZ_API LayerStack final {
public:
    LayerStack();
    ~LayerStack();

    void pushLayer(Layer* layer);
    void pushOverlay(Layer* overlay);

    void popLayer(Layer* layer);
    void popOverlay(Layer* overlay);

    std::vector<Layer*>::iterator begin() { return m_layers.begin(); }
    std::vector<Layer*>::iterator end() { return m_layers.end(); }

private:
    std::vector<Layer*> m_layers;
    size_t m_overlay_begin;
};


}


#endif
