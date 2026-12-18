#pragma once

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

namespace Ygg {
    class Surface {
    public:
        Surface(const Surface&) = delete;
        Surface& operator=(const Surface&) = delete;

        Surface(GLFWwindow* window, VkInstance instance);
        ~Surface();

        [[nodiscard]] VkSurfaceKHR GetSurface() const { return m_surface; }

    private:
        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
        VkInstance m_instance = VK_NULL_HANDLE;
    };
} // namespace Ygg