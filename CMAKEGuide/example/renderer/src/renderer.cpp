#include "renderer.hpp"
#include "core.hpp"
#if HAS_SDL
#include <SDL3/SDL.h>
#endif

namespace renderer {
    int value() noexcept {
        return core::value() * 2;
    }
    int sdl_version() noexcept {
#if HAS_SDL
        return SDL_GetVersion();
#else
        return 0;
#endif
    }
}

