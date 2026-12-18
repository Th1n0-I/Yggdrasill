#pragma once
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <string>

namespace Ygg {
    class Window {
    public:
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        Window(const std::string& title, int width, int height);
        ~Window();

        [[nodiscard]] GLFWwindow* GetWindow() const { return m_window; }

    private:
        GLFWwindow* m_window;
    };
} // namespace Ygg