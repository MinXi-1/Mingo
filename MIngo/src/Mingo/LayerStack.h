#pragma once
#include "mgpch.h"
#include "Core.h"
#include "Layer.h"
namespace Mingo {
    class LayerStack
    {
    public:
        LayerStack();
        ~LayerStack();
        void PushLayer(Layer*);
        void PushOverLay(Layer*);
        void PopLayer(Layer*);
        void PopOverLay(Layer*);
        std::vector<Layer*>::iterator begin() { return m_Layers.begin(); }
        std::vector<Layer*>::iterator end() { return m_Layers.end(); }
    private:
        std::vector<Layer*> m_Layers;
        std::vector<Layer*>::iterator m_LayerInsert;
    };
}