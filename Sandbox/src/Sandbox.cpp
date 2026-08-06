#include <Mingo.h>
class Sandbox:public Mingo::Application
{
public:
	Sandbox() {

	}

	~Sandbox(){

	}
private:

};
Mingo::Application* Mingo::CreateApplication() {
	return new Sandbox();
}