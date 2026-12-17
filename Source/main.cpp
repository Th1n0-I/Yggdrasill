#include "Renderer/Vulkan/window.h"
#include "app.h"
#include <iostream>
#include <stdexcept>

int main() {
    try {
        Ygg::App app("Yggdrasill", 800, 600);
        app.Run();
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}