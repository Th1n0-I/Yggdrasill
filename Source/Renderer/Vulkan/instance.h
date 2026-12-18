#pragma once
#include "vulkan/vulkan.h"

namespace Ygg {
    class Instance {
    public:
        Instance(const Instance&) = delete;
        Instance& operator=(const Instance&) = delete;

        Instance();
        ~Instance();

        [[nodiscard]] VkInstance GetInstance() const { return m_instance; }

    private:
        VkInstance m_instance = VK_NULL_HANDLE;
    };
} // namespace Ygg