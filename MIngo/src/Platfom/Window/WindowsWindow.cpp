#include "mgpch.h"
#include "WindowsWindow.h"
#include "Mingo/Log.h"
#include "Mingo/Events/ApplicationEvent.h"
#include "Mingo/Events/KeyEvent.h"
#include "Mingo/Events/MouseEvent.h"
#include "glad/gl.h"
namespace Mingo {
#ifdef MG_PLATFORM_WINDOWS
    Window* Window::Create(const WindowProps& props) {
        return new WindowsWindow(props);
    }
#endif
    static void GLFWErrorCallback(int error, const char* description) {
        MG_CORE_ERROR("GLFW Error ({0}): {1}", error, description);
    }
    static bool s_GLFWInitialized = false;
    WindowsWindow::WindowsWindow(const WindowProps& props) {
        Init(props);
    }
    WindowsWindow::~WindowsWindow() {
        Shutdown();
    }
    void WindowsWindow::Init(const WindowProps& props) {
        m_Data.Title = props.Title;
        m_Data.Width = props.Width;
        m_Data.Height = props.Height;
        MG_CORE_INFO("Creating window {0} ({1}, {2})", props.Title, props.Width, props.Height);
        glfwSetErrorCallback(GLFWErrorCallback);
        if (!s_GLFWInitialized) {
            int success = glfwInit();
            MG_CORE_ASSERT(success, "Could not initialize GLFW!");
            s_GLFWInitialized = true;
        }
        m_Window = glfwCreateWindow((int)props.Width, (int)props.Height, m_Data.Title.c_str(), nullptr, nullptr);
        glfwMakeContextCurrent(m_Window);
        int status = gladLoaderLoadGL();
        MG_ASSERT(status, "Failed to init Glad!");
        glfwSetWindowUserPointer(m_Window, &m_Data);
        SetVSync(true);
        glfwSetCharCallback(m_Window, [](GLFWwindow* window, unsigned int character)
        {
                WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
                KeyTypedEvent event(character);
                data.EventCallback(event);
        });
        glfwSetWindowSizeCallback(m_Window, [](GLFWwindow* window, int width, int height)
        {
                WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
                data.Width = width;
                data.Height = height;
                WindowResizeEvent event(width, height);
                data.EventCallback(event);
        });
        glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window)
        {
                WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
                WindowCloseEvent event;
                data.EventCallback(event);
        });
        glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int scancode, int action, int mods)
            {
                WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
                switch (action)
                {
                case GLFW_PRESS:
                {
                    KeyPressedEvent event(key, 0);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_RELEASE:
                {
                    KeyReleasedEvent event(key);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_REPEAT:
                {
                    KeyPressedEvent event(key, 1);
                    data.EventCallback(event);
                    break;
                }
                }
            });
        glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int mods)
            {
                WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
                switch (action)
                {
                case GLFW_PRESS:
                {
                    MouseButtonPressedEvent event(button);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_RELEASE:
                {
                    MouseButtonReleasedEvent event(button);
                    data.EventCallback(event);
                    break;
                }
                }
            });
        glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xOffset, double yOffset)
            {
                WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
                MouseScrolledEvent event((float)xOffset, (float)yOffset);
                data.EventCallback(event);
            });
        glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPos, double yPos)
            {
                WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
                MouseMovedEvent event((float)xPos, (float)yPos);
                data.EventCallback(event);
            });
    }
    void WindowsWindow::Shutdown() {
        glfwDestroyWindow(m_Window);
    }
    void WindowsWindow::OnUpdate() {
        glfwPollEvents();
        glfwSwapBuffers(m_Window);
    }
    void WindowsWindow::SetVSync(bool enabled) {
        if (enabled)
            glfwSwapInterval(1);
        else
            glfwSwapInterval(0);
        m_Data.VSync = enabled;
    }
}
