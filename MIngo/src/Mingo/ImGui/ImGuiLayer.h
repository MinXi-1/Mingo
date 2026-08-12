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
        void OnAttach();
        void OnDetach();
        void OnUpdate();
        void OnEvent(Event& e);

    private:
        bool MouseMoveCallBack(MouseMovedEvent& e);
        bool MouseButtonPressedCallBack(MouseButtonPressedEvent& e);
        bool MouseButtonReleasedCallBack(MouseButtonReleasedEvent& e);
        bool MouseScrolledCallBack(MouseScrolledEvent& e);
        bool WindowResizeCallBack(WindowResizeEvent& e);
        bool KeyPressedCallBack(KeyPressedEvent& e);
        bool KeyReleasedCallBack(KeyReleasedEvent& e);
        bool KeyTypedCallBack(KeyTypedEvent& e);
        float m_Time = 0;
    };
}