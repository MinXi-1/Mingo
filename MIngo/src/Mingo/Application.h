#pragma once
#include "Core.h"
#include "Events/Event.h"
#include "Events/ApplicationEvent.h"
#include "LayerStack.h"
#include "Window.h"
#include "Mingo/ImGui/ImGuiLayer.h"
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
        static inline Application* Instance() { return s_Instance; }
        inline Window& GetWindow() { return *m_Window; }
    private:
        bool m_Running = true;
        std::unique_ptr<Window> m_Window;
        ImGuiLayer* m_ImGuiLayer;
        LayerStack m_LayerStack;
        static Application* s_Instance;
	};
	Application* CreateApplication();
}
