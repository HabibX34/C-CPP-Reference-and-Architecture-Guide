//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! SDL3 multiwindow render loop and dispatch
//! ============================================================================
/// Target  Windows, Linux and macOS · SDL3 3.2 or newer
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// Two windows draw a texture and respond independently to exposure, resize and close. Clean
/// windows sleep.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <array>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <utility>
#include <vector>

void check(bool ok) {
    if (!ok)
        throw std::runtime_error(SDL_GetError());
}
struct SDLRuntime {
    ~SDLRuntime() {
        SDL_Quit();
    }
};
using Window = std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)>;
using Renderer = std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)>;
using Texture = std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)>;

struct WindowState {
    Window window{nullptr, SDL_DestroyWindow};
    Renderer renderer{nullptr, SDL_DestroyRenderer};
    Texture texture{nullptr, SDL_DestroyTexture};
    bool dirty = true;
};
class WindowRegistry {
  public:
    void create(const char *title, bool combined) {
        auto state = std::make_unique<WindowState>();
        constexpr auto flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
        if (combined) {
            SDL_Window *window{};
            SDL_Renderer *renderer{};
            check(SDL_CreateWindowAndRenderer(title, 480, 320, flags, &window, &renderer));
            state->window.reset(window);
            state->renderer.reset(renderer);
        } else {
            state->window.reset(SDL_CreateWindow(title, 480, 320, flags));
            check(bool(state->window));
            state->renderer.reset(SDL_CreateRenderer(state->window.get(), nullptr));
            check(bool(state->renderer));
        }
        state->texture.reset(SDL_CreateTexture(state->renderer.get(), SDL_PIXELFORMAT_RGBA32,
                                               SDL_TEXTUREACCESS_STATIC, 2, 2));
        check(bool(state->texture));
        constexpr std::array<Uint8, 16> pixels{30,  120, 220, 255, 70, 190, 150, 255,
                                               255, 190, 80,  255, 45, 45,  60,  255};
        check(SDL_UpdateTexture(state->texture.get(), nullptr, pixels.data(), 8));
        const auto id = SDL_GetWindowID(state->window.get());
        check(id != 0);
        windows.emplace(id, std::move(state));
    }
    std::map<SDL_WindowID, std::unique_ptr<WindowState>> windows;
};
class UiDispatcher {
  public:
    explicit UiDispatcher(Uint32 event) : event_(event) {}
    bool post(std::function<void()> work) {
        {
            std::lock_guard lock(mutex_);
            if (queue_.size() >= 64)
                return false;
            queue_.push_back(std::move(work));
        }
        SDL_Event wake{};
        wake.type = event_;
        SDL_PushEvent(&wake);
        return true;
    }
    void drain() {
        std::vector<std::function<void()>> work;
        {
            std::lock_guard lock(mutex_);
            work.swap(queue_);
        }
        for (auto &call : work)
            call();
    }

  private:
    Uint32 event_;
    std::mutex mutex_;
    std::vector<std::function<void()>> queue_;
};
struct DirtyWindowPolicy {
    static bool invalidates(Uint32 type) {
        return type == SDL_EVENT_WINDOW_EXPOSED || type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED ||
               type == SDL_EVENT_WINDOW_RESTORED;
    }
};
struct RenderBackend {
    static void draw(WindowState &state) {
        int w{}, h{};
        check(SDL_GetWindowSizeInPixels(state.window.get(), &w, &h));
        if (!w || !h) {
            state.dirty = false;
            return;
        }
        auto *r = state.renderer.get();
        check(SDL_SetRenderDrawColor(r, 20, 25, 35, 255));
        check(SDL_RenderClear(r));
        SDL_FRect rect{w * .15f, h * .15f, w * .7f, h * .7f};
        check(SDL_RenderTexture(r, state.texture.get(), nullptr, &rect));
        check(SDL_RenderPresent(r));
        state.dirty = false;
    }
};
struct FrameScheduler {
    WindowRegistry &registry;
    UiDispatcher &ui;
    bool running = true;
    void dispatch(const SDL_Event &e) {
        if (e.type == SDL_EVENT_QUIT)
            running = false;
        else if (e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
            registry.windows.erase(e.window.windowID);
        else if (DirtyWindowPolicy::invalidates(e.type)) {
            auto i = registry.windows.find(e.window.windowID);
            if (i != registry.windows.end())
                i->second->dirty = true;
        }
    }
    bool step() {
        SDL_Event e{};
        bool dirty = false;
        for (const auto &item : registry.windows)
            dirty |= item.second->dirty;
        if (!dirty && SDL_WaitEventTimeout(&e, 100))
            dispatch(e);
        while (SDL_PollEvent(&e))
            dispatch(e);
        ui.drain();
        if (!running || registry.windows.empty())
            return false;
        for (const auto &item : registry.windows)
            if (item.second->dirty)
                RenderBackend::draw(*item.second);
        return true;
    }
};
int main(int, char **) try {
    check(SDL_Init(SDL_INIT_VIDEO));
    const SDLRuntime runtime;
    WindowRegistry registry;
    registry.create("Explicit SDL3 backend", false);
    registry.create("Combined SDL3 setup", true);
    const auto event = SDL_RegisterEvents(1);
    check(event != 0);
    UiDispatcher ui(event);
    std::jthread producer([&] {
        ui.post([&] {
            for (const auto &item : registry.windows)
                item.second->dirty = true;
        });
    });
    FrameScheduler loop{registry, ui};
    while (loop.step()) {
    }
    return 0;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
