#include "mgpch.h"
#include "Application.h"
#include "Log.h"
namespace Mingo {
#define BIND_EVENT_FN(x) std::bind(&Application::x,this,std::placeholders::_1)
    void Application::OnEvent(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(OnWindowsClose));
        MG_CORE_TRACE(e.ToString());
        for (auto it = m_LayerStack.end();it != m_LayerStack.begin();)
        {
            (*--it)->OnEvent(e);
            if (e.m_Handled)
                break;
        }
    }
    Application::Application() {
        m_Window = std::unique_ptr<Window>(Window::Create());
        m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));
    }
    void Application::PushLayer(Layer* layer) {
        m_LayerStack.PushLayer(layer);
    }
    void Application::PushOverLay(Layer* layer) {
        m_LayerStack.PushOverLay(layer);
    }
    bool Application::OnWindowsClose(WindowCloseEvent& e) {
        m_Running = false;
        return true;
    }
    Application::~Application() {
    }
    void Application::Run() {
        while (m_Running)
        {
            m_Window->OnUpdate();
            for (auto o:m_LayerStack)
            {
                o->OnUpdate();
            }
        }
    }
}