#pragma once
#ifdef MG_PALTFORM_WIONDOWS
extern Mingo::Application* Mingo::CreateApplication();

int main(int argc, char** argv) {
	auto app = Mingo::CreateApplication();
	app->Run();
	delete app;
	return 0;
}
#endif // MG_PALTFORM_WIONDOWS
