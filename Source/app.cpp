#include "app.h"
#include <string>
#include <glfw/glfw3.h>
#include <stdexcept>

namespace Ygg {
    App::App(const std::string& title, int width, int height) : m_window(title, width, height), m_instance(), m_surface(m_window.GetWindow(), m_instance.GetInstance()), m_device(m_instance.GetInstance(), m_surface.GetSurface()) {}

    void App::Run() {
        while (!glfwWindowShouldClose(m_window.GetWindow())) {
            glfwPollEvents();
        }
    }
} // namespace Ygg