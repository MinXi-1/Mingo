#include "mgpch.h"
#include "LayerStack.h"
namespace Mingo {
    LayerStack::LayerStack() {
    }
    LayerStack::~LayerStack() {
        for (auto o : m_Layers) {
            delete o;
        }
    }
    void LayerStack::PushLayer(Layer* layer) {
        m_Layers.emplace(m_LayerInsertIndex + m_Layers.begin(), layer);
        m_LayerInsertIndex++;
    }
    void LayerStack::PushOverLay(Layer* layer) {
        m_Layers.emplace_back(layer);
    }
    void LayerStack::PopLayer(Layer* layer) {
        auto it = std::find(m_Layers.begin(), m_Layers.end(),layer);
        if (it != m_Layers.end()) {
            m_Layers.erase(it);
            m_LayerInsertIndex--;
        }
    }
    void LayerStack::PopOverLay(Layer* layer) {
        auto it = std::find(m_Layers.begin(), m_Layers.end(), layer);
        if (it != m_Layers.end()) {
            m_Layers.erase(it);
        }
    }
}