#include <iostream>
#include "core.hpp"
#include "config.hpp"
#if HAS_RENDERER
#include "renderer.hpp"
#endif

int main() {
    std::cout << MYPROJECT_NAME << " " << MYPROJECT_VERSION << '\n';
    std::cout << "core value: " << core::value() << '\n';
#if HAS_RENDERER
    std::cout << "renderer value: " << renderer::value() << '\n';
    if (const int version = renderer::sdl_version(); version != 0) {
        std::cout << "SDL version: " << version << '\n';
    }
#endif
    return 0;
}

