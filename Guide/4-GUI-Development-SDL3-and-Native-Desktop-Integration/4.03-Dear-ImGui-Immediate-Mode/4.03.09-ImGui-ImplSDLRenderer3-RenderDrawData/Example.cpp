//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03.09] ImGui_ImplSDLRenderer3_RenderDrawData — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Process every SDL event before starting the next ImGui frame. Pair Begin with End
/// even when Begin returns false. Render draw data before presenting, and destroy backend state
/// before the ImGui context.
/// Expected result: F2 toggles the overlay. Stop the platform and renderer backends before
/// destroying the SDL resources.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/imgui_overlay/main.cpp
/// Platform: Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// Build target: guide_4_03_09

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>
#include <imgui.h>
#include <iostream>
#include <memory>
#include <stdexcept>

void check(bool ok) {
    if (!ok)
        throw std::runtime_error(SDL_GetError());
}
struct Runtime {
    ~Runtime() {
        SDL_Quit();
    }
};
/// [4.03.16] OverlayController: Tracks visibility and submits immediate-mode widgets between
/// frame boundaries. UI capture and application commands are explicit.
struct OverlayController {
    bool visible = true;
    void toggle() {
        visible = !visible;
    }
    void draw() {
        if (!visible)
            return;
        /// [4.03.13] ImGui::Begin: Begins submitting an ImGui window. The return indicates whether its
        /// contents should be submitted for this frame.
        if (ImGui::Begin("Reference overlay", &visible)) {
            ImGui::TextUnformatted("F2 toggles this overlay");
            ImGui::Text("Frame rate %.1f", ImGui::GetIO().Framerate);
        }
        /// [4.03.14] ImGui::End: Closes the current window submission scope.
        ImGui::End();
    }
};
struct Backends {
    /// [4.03.01] ImGui::CreateContext: Creates and selects a Dear ImGui context holding UI state and
    /// optional shared fonts.
    ImGuiContext *context = ImGui::CreateContext();
    bool input{}, renderer{};
    ~Backends() {
        if (renderer)
            /// [4.03.11] ImGui_ImplSDLRenderer3_Shutdown: Releases backend-specific renderer state and
            /// associated resources.
            ImGui_ImplSDLRenderer3_Shutdown();
        if (input)
            /// [4.03.12] ImGui_ImplSDL3_Shutdown: Releases platform backend state.
            ImGui_ImplSDL3_Shutdown();
        if (context)
            /// [4.03.04] ImGui::DestroyContext: Destroys a context and its owned UI state. A null argument
            /// selects the current context.
            ImGui::DestroyContext(context);
    }
};
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int, char **) try {
    check(SDL_Init(SDL_INIT_VIDEO));
    const Runtime runtime;
    SDL_Window *w{};
    SDL_Renderer *r{};
    check(SDL_CreateWindowAndRenderer("SDL3 and ImGui", 820, 540, SDL_WINDOW_RESIZABLE, &w, &r));
    std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window(w, SDL_DestroyWindow);
    std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> renderer(r, SDL_DestroyRenderer);
    Backends backends;
    if (!backends.context)
        throw std::runtime_error("ImGui context");
    /// [4.03.05] ImGui_ImplSDL3_InitForSDLRenderer: Installs the SDL3 platform backend configured for
    /// SDL_Renderer. It stores platform input and timing state.
    backends.input = ImGui_ImplSDL3_InitForSDLRenderer(w, r);
    if (!backends.input)
        throw std::runtime_error("ImGui SDL3 backend");
    /// [4.03.08] ImGui_ImplSDLRenderer3_Init: Registers the SDL_Renderer3 backend for the current
    /// context.
    backends.renderer = ImGui_ImplSDLRenderer3_Init(r);
    if (!backends.renderer)
        throw std::runtime_error("ImGui SDL renderer backend");
    SDL_SetRenderVSync(r, 1);
    OverlayController overlay;
    bool running = true;
    while (running) {
        SDL_Event e{};
        while (SDL_PollEvent(&e)) {
            /// [4.03.06] ImGui_ImplSDL3_ProcessEvent: Feeds one SDL event into the Dear ImGui platform
            /// backend. The app still owns event dispatch and global lifecycle handling.
            ImGui_ImplSDL3_ProcessEvent(&e);
            if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
                running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F2)
                overlay.toggle();
        }
        if (!running)
            break;
        /// [4.03.10] ImGui_ImplSDLRenderer3_NewFrame: Performs per-frame setup for the renderer backend.
        ImGui_ImplSDLRenderer3_NewFrame();
        /// [4.03.07] ImGui_ImplSDL3_NewFrame: Updates platform IO and timing for a frame.
        ImGui_ImplSDL3_NewFrame();
        /// [4.03.02] ImGui::NewFrame: Starts a new immediate-mode frame after input/backend updates.
        /// Widgets called later describe that frame.
        ImGui::NewFrame();
        overlay.draw();
        /// [4.03.03] ImGui::Render: Finalizes the ImGui frame and makes draw data available. The renderer
        /// backend converts this draw data into graphics work.
        ImGui::Render();
        check(SDL_SetRenderDrawColor(r, 26, 32, 43, 255));
        check(SDL_RenderClear(r));
        //# [4.03.09] ImGui_ImplSDLRenderer3_RenderDrawData: Submits ImGui's clip rectangles, textures and
        //# geometry through SDL's renderer.
        /// [4.03.15] ImGui::GetDrawData: Returns current frame draw lists for a renderer backend.
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), r);
        check(SDL_RenderPresent(r));
        SDL_Delay(1);
    }
    return 0;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
