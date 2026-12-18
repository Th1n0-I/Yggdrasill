#include "app.h"
#include <string>
#include <glfw/glfw3.h>
#include <stdexcept>

namespace Ygg {
    App::App(const std::string& title, uint32_t width, uint32_t height) : m_window(title, width, height), m_instance(), m_surface(m_window.GetWindow(), m_instance.GetInstance()), m_device(m_instance.GetInstance(), m_surface.GetSurface()), m_swapchain(m_device.GetDevice(), m_surface.GetSurface  (), width, height) {}

    void App::Run() {
        while (!glfwWindowShouldClose(m_window.GetWindow())) {
            glfwPollEvents();
        }
    }
} // namespace Ygg