//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! SDL3 and Dear ImGui overlay lifecycle
//! ============================================================================
/// Target  Windows, Linux and macOS · SDL3 and pinned Dear ImGui source
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// F2 toggles the overlay. Stop the platform and renderer backends before destroying the SDL
/// resources.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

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
struct OverlayController {
    bool visible = true;
    void toggle() {
        visible = !visible;
    }
    void draw() {
        if (!visible)
            return;
        if (ImGui::Begin("Reference overlay", &visible)) {
            ImGui::TextUnformatted("F2 toggles this overlay");
            ImGui::Text("Frame rate %.1f", ImGui::GetIO().Framerate);
        }
        ImGui::End();
    }
};
struct Backends {
    ImGuiContext *context = ImGui::CreateContext();
    bool input{}, renderer{};
    ~Backends() {
        if (renderer)
            ImGui_ImplSDLRenderer3_Shutdown();
        if (input)
            ImGui_ImplSDL3_Shutdown();
        if (context)
            ImGui::DestroyContext(context);
    }
};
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
    backends.input = ImGui_ImplSDL3_InitForSDLRenderer(w, r);
    if (!backends.input)
        throw std::runtime_error("ImGui SDL3 backend");
    backends.renderer = ImGui_ImplSDLRenderer3_Init(r);
    if (!backends.renderer)
        throw std::runtime_error("ImGui SDL renderer backend");
    SDL_SetRenderVSync(r, 1);
    OverlayController overlay;
    bool running = true;
    while (running) {
        SDL_Event e{};
        while (SDL_PollEvent(&e)) {
            ImGui_ImplSDL3_ProcessEvent(&e);
            if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
                running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F2)
                overlay.toggle();
        }
        if (!running)
            break;
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
        overlay.draw();
        ImGui::Render();
        check(SDL_SetRenderDrawColor(r, 26, 32, 43, 255));
        check(SDL_RenderClear(r));
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), r);
        check(SDL_RenderPresent(r));
        SDL_Delay(1);
    }
    return 0;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
