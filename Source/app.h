#pragma once
#include <string>
#include "Renderer/Vulkan/window.h"
#include "Renderer/Vulkan/instance.h"

namespace Ygg {
    class App {
    public:
        App(const std::string& title, int width, int height);

        void Run();

    private:
        Window m_window;
        Instance m_instance;
    };
} // namespace Ygg