#include "surface.h"
#include <stdexcept>

namespace Ygg {
    Surface::Surface(GLFWwindow* window, VkInstance instance) : m_instance(instance) {
        if (glfwCreateWindowSurface(m_instance, window, nullptr, &m_surface) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create Vulkan surface");
        }
    }

    Surface::~Surface() {
        if (m_surface != VK_NULL_HANDLE) {
            vkDestroySurfaceKHR(m_instance, m_surface, nullptr);
        }
    }
} // namespace Ygg