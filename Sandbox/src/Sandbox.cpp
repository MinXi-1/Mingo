#include <Mingo.h>
class ExampleLayer :public Mingo::Layer
{
public:
    void OnUpdate()override {
        MG_INFO("Example::Update");
    }
    void OnEvent(Mingo::Event& e)override {
        MG_TRACE(e.ToString());
    }
};
class Sandbox :public Mingo::Application
{
public:
    Sandbox() {}
    ~Sandbox(){}
private:

};
Mingo::Application* Mingo::CreateApplication() {
	return new Sandbox();
}