#pragma once
#ifdef MG_PLATFORM_WINDOWS
extern Mingo::Application* Mingo::CreateApplication();
int main(int argc, char** argv) {
    Mingo::Log::Init();
    MG_CORE_INFO("initialize Log!");
    auto app = Mingo::CreateApplication();
    app->Run();
    delete app;
    return 0;
}
#endif
