#pragma once
#include <string>
#include "Renderer/Vulkan/window.h"
#include "Renderer/Vulkan/instance.h"
#include "Renderer/Vulkan/surface.h"
#include "Renderer/Vulkan/device.h"
#include "Renderer/Vulkan/swapchain.h"

namespace Ygg {
    class App {
    public:
        App(const std::string& title, uint32_t width, uint32_t height);

        void Run();

    private:
        Window m_window;
        Instance m_instance;
        Surface m_surface;
        Device m_device;
        Swapchain m_swapchain;
    };
} // namespace Ygg