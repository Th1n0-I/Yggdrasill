#pragma once
#include "window.h"
#include <stdexcept>

namespace Ygg {
    Window::Window(const std::string& title, int width, int height) {
        if (!glfwInit()) {
            throw std::runtime_error("Failed to initialize GLFW");
        }

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        m_window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);

        if (!m_window) {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }

        return;
    }

    Window::~Window() {
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }
} // namespace Ygg