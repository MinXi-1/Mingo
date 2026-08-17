#include "mgpch.h"
#include "WindowInput.h"
#include "GLFW/glfw3.h"
#include "Mingo/Application.h"
namespace Mingo {
    Input *Input::s_Instance = new WindowInput();

    bool WindowInput::IsKeyPressedImp(int keycode)
    {
        int state = glfwGetKey((GLFWwindow*)Application::Instance()->GetWindow().GetActiveWindow(), keycode);
        return state == GLFW_PRESS || state == GLFW_REPEAT;
    }
    bool WindowInput::IsMousePressedImp(int button)
    {
        int state = glfwGetMouseButton((GLFWwindow*)Application::Instance()->GetWindow().GetActiveWindow(), button);
        return state == GLFW_PRESS || state == GLFW_REPEAT;
    }
    std::pair<float, float> WindowInput::GetMousePositionImp()
    {
        double x,y;
        glfwGetCursorPos((GLFWwindow*)Application::Instance()->GetWindow().GetActiveWindow(), &x, &y);
        return std::pair<float, float>(x,y);
    }
    float WindowInput::GetMouseXImp()
    {
        double x, y;
        glfwGetCursorPos((GLFWwindow*)Application::Instance()->GetWindow().GetActiveWindow(), &x, &y);
        return x;
    }
    float WindowInput::GetMouseYImp()
    {
        double x, y;
        glfwGetCursorPos((GLFWwindow*)Application::Instance()->GetWindow().GetActiveWindow(), &x, &y);
        return y;
    }
}