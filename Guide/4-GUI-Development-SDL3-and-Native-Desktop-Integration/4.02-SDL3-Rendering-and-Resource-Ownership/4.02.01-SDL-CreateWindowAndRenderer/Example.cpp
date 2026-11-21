//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02.01] SDL_CreateWindowAndRenderer — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Initialize SDL on the UI thread, route events by window ID, and destroy textures and
/// renderers before their windows. The worker posts a UI task; the UI thread owns window
/// operations. Dirty state prevents unnecessary redraws.
/// Expected result: Two windows draw a texture and respond independently to exposure, resize and
/// close. Clean windows sleep.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/sdl_window/main.cpp
/// Platform: Windows, Linux and macOS · SDL3 3.2 or newer
/// Build target: guide_4_02_01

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
        /// [4.01.03] SDL_GetError: Returns the current thread's SDL error text. A previous error can
        /// remain after a successful call.
        throw std::runtime_error(SDL_GetError());
}
struct SDLRuntime {
    ~SDLRuntime() {
        /// [4.01.02] SDL_Quit: Shuts down SDL subsystems and global state. Order application-owned
        /// resources before global shutdown.
        SDL_Quit();
    }
};
/// [4.01.05] SDL_DestroyWindow: Destroys SDL's window and its native resources. Retained IDs or
/// pointers can no longer be used as live windows.
using Window = std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)>;
/// [4.02.03] SDL_DestroyRenderer: Destroys a renderer and its rendering resources. Any previously
/// retained dependent texture pointers are invalid.
using Renderer = std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)>;
/// [4.02.10] SDL_DestroyTexture: Releases an SDL texture. The texture remains a renderer-specific
/// object throughout its lifetime.
using Texture = std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)>;

struct WindowState {
    Window window{nullptr, SDL_DestroyWindow};
    Renderer renderer{nullptr, SDL_DestroyRenderer};
    Texture texture{nullptr, SDL_DestroyTexture};
    bool dirty = true;
};
/// [4.01.11] WindowRegistry: Tracks live windows by SDL_WindowID and ties renderer state to
/// window ownership. Events locate a live target by ID.
class WindowRegistry {
  public:
    void create(const char *title, bool combined) {
        auto state = std::make_unique<WindowState>();
        constexpr auto flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
        if (combined) {
            SDL_Window *window{};
            SDL_Renderer *renderer{};
            //# [4.02.01] SDL_CreateWindowAndRenderer: Creates a window and its default SDL renderer together.
            //# It offers a compact initialization path for the common 2D case.
            check(SDL_CreateWindowAndRenderer(title, 480, 320, flags, &window, &renderer));
            state->window.reset(window);
            state->renderer.reset(renderer);
        } else {
            /// [4.01.04] SDL_CreateWindow: Creates a native window through SDL's chosen video backend. Window
            /// size and pixel size can differ at high density.
            state->window.reset(SDL_CreateWindow(title, 480, 320, flags));
            check(bool(state->window));
            /// [4.02.02] SDL_CreateRenderer: Creates the SDL rendering backend for an existing window. The
            /// optional name selects a driver.
            state->renderer.reset(SDL_CreateRenderer(state->window.get(), nullptr));
            check(bool(state->renderer));
        }
        /// [4.02.07] SDL_CreateTexture: Creates a texture bound to a renderer and its chosen backend.
        /// Access mode controls update and target usage.
        state->texture.reset(SDL_CreateTexture(state->renderer.get(), SDL_PIXELFORMAT_RGBA32,
                                               SDL_TEXTUREACCESS_STATIC, 2, 2));
        check(bool(state->texture));
        constexpr std::array<Uint8, 16> pixels{30,  120, 220, 255, 70, 190, 150, 255,
                                               255, 190, 80,  255, 45, 45,  60,  255};
        /// [4.02.08] SDL_UpdateTexture: Transfers caller-provided pixels to a texture or subrectangle.
        /// Pitch is bytes per source row.
        check(SDL_UpdateTexture(state->texture.get(), nullptr, pixels.data(), 8));
        const auto id = SDL_GetWindowID(state->window.get());
        check(id != 0);
        /// std::move permits ownership transfer; the receiving operation performs the move.
        windows.emplace(id, std::move(state));
    }
    std::map<SDL_WindowID, std::unique_ptr<WindowState>> windows;
};
/// [4.01.10] UiDispatcher: Queues bounded work for the UI thread and pushes a user event to wake
/// the loop. The fallback timeout ensures a dropped wake does not strand queued work.
class UiDispatcher {
  public:
    explicit UiDispatcher(Uint32 event) : event_(event) {}
    bool post(std::function<void()> work) {
        {
            std::lock_guard lock(mutex_);
            if (queue_.size() >= 64)
                return false;
            /// std::move permits ownership transfer; the receiving operation performs the move.
            queue_.push_back(std::move(work));
        }
        /// [4.01.09] SDL_Event: A tagged union with a common event type field and type-specific payload.
        /// Event payload ownership depends on the event.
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
/// [4.02.12] DirtyWindowPolicy: Marks a window dirty when exposed, resized or otherwise
/// invalidated. This is per-window state.
struct DirtyWindowPolicy {
    static bool invalidates(Uint32 type) {
        return type == SDL_EVENT_WINDOW_EXPOSED || type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED ||
               type == SDL_EVENT_WINDOW_RESTORED;
    }
};
/// [4.02.11] RenderBackend: Encapsulates one complete frame from clear through texture draw and
/// present. The caller holds the UI thread and window ownership.
struct RenderBackend {
    static void draw(WindowState &state) {
        int w{}, h{};
        /// [4.01.06] SDL_GetWindowSizeInPixels: Queries the current backing pixel dimensions for a
        /// window. Pixel size affects render targets and DPI-sensitive resources.
        check(SDL_GetWindowSizeInPixels(state.window.get(), &w, &h));
        if (!w || !h) {
            state.dirty = false;
            return;
        }
        auto *r = state.renderer.get();
        /// [4.02.04] SDL_SetRenderDrawColor: Sets renderer state used by clear and primitive drawing
        /// operations. Color is passed in 8-bit channels.
        check(SDL_SetRenderDrawColor(r, 20, 25, 35, 255));
        /// [4.02.05] SDL_RenderClear: Clears the current rendering target using the draw color. It
        /// applies to the whole target rather than the current viewport region.
        check(SDL_RenderClear(r));
        SDL_FRect rect{w * .15f, h * .15f, w * .7f, h * .7f};
        /// [4.02.09] SDL_RenderTexture: Queues a textured draw using optional floating-point source and
        /// destination rectangles.
        check(SDL_RenderTexture(r, state.texture.get(), nullptr, &rect));
        /// [4.02.06] SDL_RenderPresent: Presents the completed render target for the window. The
        /// post-present backbuffer content must be treated as invalid.
        check(SDL_RenderPresent(r));
        state.dirty = false;
    }
};
/// [4.01.12] FrameScheduler: Runs one iteration that waits when all windows are clean and drains
/// events and posted work before rendering.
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
        /// [4.01.08] SDL_WaitEventTimeout: Waits for an event up to a millisecond timeout. This supports
        /// an idle loop that avoids busy polling.
        if (!dirty && SDL_WaitEventTimeout(&e, 100))
            dispatch(e);
        /// [4.01.07] SDL_PollEvent: Retrieves a queued event without waiting, pumping on the main thread
        /// as appropriate.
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
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int, char **) try {
    /// [4.01.01] SDL_Init: Initializes requested subsystems and their dependencies. Video and UI
    /// operations follow SDL's main-thread rules.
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
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
