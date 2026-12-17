#pragma once
#include <string>
#include "Renderer/Vulkan/window.h"
#include "Renderer/Vulkan/instance.h"
#include "Renderer/Vulkan/surface.h"
#include "Renderer/Vulkan/device.h"

namespace Ygg {
    class App {
    public:
        App(const std::string& title, int width, int height);

        void Run();

    private:
        Window m_window;
        Instance m_instance;
        Surface m_surface;
        Device m_device;
    };
} // namespace Ygg