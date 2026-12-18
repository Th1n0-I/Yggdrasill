#pragma once

#include <vulkan/vulkan.h>

namespace Ygg {
    class Device {
    public:
        Device(const Device&) = delete;
        Device& operator=(const Device&) = delete;

        Device(VkInstance instance, VkSurfaceKHR surface);
        ~Device();

        [[nodiscard]] VkDevice GetDevice() const { return m_device; }
        [[nodiscard]] uint32_t GetGraphicsQueueFamilyIndex() const { return m_graphicsQueueFamilyIndex; }
        [[nodiscard]] VkQueue GetGraphicsQueue() const { return m_queue; }

    private:
        VkDevice m_device = VK_NULL_HANDLE;
        VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
        uint32_t m_graphicsQueueFamilyIndex = UINT32_MAX;
        VkQueue m_queue = VK_NULL_HANDLE;
    };
} // namespace Ygg