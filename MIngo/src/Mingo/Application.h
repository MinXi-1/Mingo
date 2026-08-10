#pragma once
#include "Core.h"
#include "Events/Event.h"
#include "Events/ApplicationEvent.h"
#include "LayerStack.h"
#include "Window.h"
namespace Mingo {
	class MINGO_API Application{
	public:
		Application();
		virtual ~Application();
		void Run();
        void OnEvent(Event& e);
        bool OnWindowsClose(WindowCloseEvent& e);
        void PushLayer(Layer*);
        void PushOverLay(Layer*);
    private:
        bool m_Running = true;
        std::unique_ptr<Window> m_Window;
        LayerStack m_LayerStack;
	};
	Application* CreateApplication();
}
