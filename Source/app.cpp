#include "app.h"
#include <string>
#include <glfw/glfw3.h>
#include <stdexcept>

namespace Ygg {
    App::App(const std::string& title, int width, int height) : m_window(title, width, height), m_instance() {}

    void App::Run() {
        while (!glfwWindowShouldClose(m_window.GetWindow())) {
            glfwPollEvents();
        }
    }
} // namespace Ygg