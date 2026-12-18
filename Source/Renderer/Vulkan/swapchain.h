#pragma once

#include <vulkan/vulkan.h>
#include <vector>

namespace Ygg {
    class Swapchain {
    public:
        Swapchain(const Swapchain&) = delete;
        Swapchain& operator=(const Swapchain&) = delete;

        Swapchain(VkDevice device, VkSurfaceKHR surface, uint32_t width, uint32_t height);
        ~Swapchain();

    private:
        VkSwapchainKHR m_swapchain = VK_NULL_HANDLE;
        std::vector<VkImage> m_images;
        std::vector<VkImageView> m_imageViews;
        VkDevice m_device = VK_NULL_HANDLE;
    };
}