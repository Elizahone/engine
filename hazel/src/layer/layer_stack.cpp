#include "Hazel/layer/layer_stack.hpp"
#include "Hazel/layer/layer.hpp"
#include <algorithm>


namespace hazel {

LayerStack::LayerStack() : m_overlay_begin(0){}
LayerStack::~LayerStack() {
    for (auto l_ptr: m_layers) {
        l_ptr->onDetach();
        delete l_ptr;
    }
}

void LayerStack::pushLayer(Layer* layer) {
    m_layers.emplace(m_layers.begin() + m_overlay_begin, layer);
    m_overlay_begin++;
}

void LayerStack::pushOverlay(Layer* overlay) {
    m_layers.emplace_back(overlay);
}

void LayerStack::popLayer(Layer* layer) {
    if (m_overlay_begin == 0) return;
    auto it = std::find(begin(), begin() + m_overlay_begin, layer);
    if (it != begin() + m_overlay_begin) {
        (*it)->onDetach();
        m_layers.erase(it);
        m_overlay_begin--;
    }
}

void LayerStack::popOverlay(Layer* overlay) {
    auto it = std::find(begin()+m_overlay_begin, end(), overlay);
    if (it != end()) {
        (*it)->onDetach();
        m_layers.erase(it);
    }
}


}
