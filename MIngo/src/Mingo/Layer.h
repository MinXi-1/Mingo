#pragma once
#include "Core.h"
#include "Events/Event.h"
namespace Mingo {
    class MINGO_API Layer {
    public:
        Layer(const std::string& name = "Layer")
            : m_DebugName(name)
        {}
        virtual ~Layer(){}
        virtual void OnAttach(){}
        virtual void OnDetach(){}
        virtual void OnUpdate(){}
        virtual void OnRender(){}
        virtual void OnEvent(Event& e){}
        inline const std::string& GetName() { return m_DebugName; }
    private:
        std::string m_DebugName;
    };
}