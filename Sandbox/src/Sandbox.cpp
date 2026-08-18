#include <Mingo.h>
class ExampleLayer :public Mingo::Layer
{
public:
    ExampleLayer()
        :Layer("ExampleLayer")
    {
    }
    void OnUpdate()override {
        if (Mingo::Input::IsKeyPressed(MG_KEY_W))
            MG_INFO("W is pressed");
    }
    void OnRender() {
        ImGui::Begin("Test");
        ImGui::Text("Hellow");
        ImGui::End();
    }
    void OnEvent(Mingo::Event& e)override {
    }
};
class Sandbox :public Mingo::Application
{
public:
    Sandbox() {
        PushLayer(new ExampleLayer());
    }
    ~Sandbox(){}
private:

};
Mingo::Application* Mingo::CreateApplication() {
	return new Sandbox();
}