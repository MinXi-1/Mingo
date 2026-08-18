#pragma once
#include "Mingo/Layer.h"
#include "Mingo/Events/MouseEvent.h"
#include "Mingo/Events/KeyEvent.h"
#include "Mingo/Events/ApplicationEvent.h"
namespace Mingo {
    class MINGO_API ImGuiLayer:public Layer
    {
    public:
        ImGuiLayer();
        ~ImGuiLayer();
        virtual void OnAttach() override;
        virtual void OnDetach() override;
        virtual void OnUpdate() override;
        virtual void OnRender() override;
        void Begin();
        void End();
    private:
        float m_Time = 0;
    };
}