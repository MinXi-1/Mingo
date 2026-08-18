#include "mgpch.h"
#include "Application.h"
#include "Log.h"
#include "glad/gl.h"
#include "Input.h"
namespace Mingo {
    Application* Application::s_Instance = nullptr;
    void Application::OnEvent(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(Application::OnWindowsClose));
        //MG_CORE_TRACE(e.ToString());
        for (auto it = m_LayerStack.end();it != m_LayerStack.begin();)
        {
            (*--it)->OnEvent(e);
            if (e.m_Handled)
                break;
        }
    }
    Application::Application() {
        MG_ASSERT(!s_Instance, "Only one Instance of application!");
        s_Instance = this;
        m_Window = std::unique_ptr<Window>(Window::Create());
        m_Window->SetEventCallback(BIND_EVENT_FN(Application::OnEvent));
        m_ImGuiLayer = new ImGuiLayer();
        PushOverLay(m_ImGuiLayer);
    }
    void Application::PushLayer(Layer* layer) {
        m_LayerStack.PushLayer(layer);
        layer->OnAttach();
    }
    void Application::PushOverLay(Layer* layer) {
        m_LayerStack.PushOverLay(layer);
        layer->OnAttach();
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
            glClearColor(1.0, 1.0, 1.0, 1.0);
            glClear(GL_COLOR_BUFFER_BIT);
            for (auto o:m_LayerStack)
                o->OnUpdate();
            m_ImGuiLayer->Begin();
            for (auto o : m_LayerStack)
                o->OnRender();
            m_ImGuiLayer->End();
            m_Window->OnUpdate();
        }
    }
}