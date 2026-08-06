#pragma once
#include "Core.h"
namespace Mingo {
	class MINGO_API Application{
	public:
		Application();
		virtual ~Application();
		void Run();
	};
	Application* CreateApplication();
}
