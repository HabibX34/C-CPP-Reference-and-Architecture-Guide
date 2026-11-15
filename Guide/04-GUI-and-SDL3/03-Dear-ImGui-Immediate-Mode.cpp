//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.03] Dear ImGui Immediate Mode
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Context and Frame

//! ================================================================
//! [4.03.01] ImGui::CreateContext
/// Header / Library  <imgui.h> · Dear ImGui core
///
//! Signature / Prototype
/// ImGuiContext* CreateContext(ImFontAtlas* shared_font_atlas = NULL);
///
//! Core Definition
/// Creates and selects a Dear ImGui context holding UI state and optional shared fonts.
//! Parameters and Return Value
/// Pass null for an owned font atlas or keep the shared atlas alive across contexts.
/// Returns a context. Shut down backends before destroying it.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.02] ImGui::NewFrame
/// Header / Library  <imgui.h> · Dear ImGui core
///
//! Signature / Prototype
/// void NewFrame();
///
//! Core Definition
/// Starts a new immediate-mode frame after input/backend updates. Widgets called later describe
/// that frame.
//! Parameters and Return Value
/// Update the renderer and platform backends first. Call UI code on the owning context thread.
/// Returns void. End the frame through Render or the documented frame termination path.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.03] ImGui::Render
/// Header / Library  <imgui.h> · Dear ImGui core
///
//! Signature / Prototype
/// void Render();
///
//! Core Definition
/// Finalizes the ImGui frame and makes draw data available. The renderer backend converts this draw
/// data into graphics work.
//! Parameters and Return Value
/// Call after balancing UI begin/end operations. Render the resulting data before the next frame
/// invalidates it.
/// Returns void. Retrieve the per-frame data with GetDrawData.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.04] ImGui::DestroyContext
/// Header / Library  <imgui.h> · Dear ImGui core
///
//! Signature / Prototype
/// void DestroyContext(ImGuiContext* ctx = NULL);
///
//! Core Definition
/// Destroys a context and its owned UI state. A null argument selects the current context.
//! Parameters and Return Value
/// Shut down the matching input and renderer backends first. Pass the intended context explicitly
/// when managing multiple contexts.
/// Returns void. References into the old context become invalid.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! SDL3 Input Backend

//! ================================================================
//! [4.03.05] ImGui_ImplSDL3_InitForSDLRenderer
/// Header / Library  <backends/imgui_impl_sdl3.h> · Dear ImGui SDL3 backend
///
//! Signature / Prototype
/// bool ImGui_ImplSDL3_InitForSDLRenderer(SDL_Window* window, SDL_Renderer* renderer);
///
//! Core Definition
/// Installs the SDL3 platform backend configured for SDL_Renderer. It stores platform input and
/// timing state.
//! Parameters and Return Value
/// Pass initialized SDL window and renderer after creating the ImGui context.
/// Returns bool. Call backend shutdown for a successful initialization.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.06] ImGui_ImplSDL3_ProcessEvent
/// Header / Library  <backends/imgui_impl_sdl3.h> · Dear ImGui SDL3 backend
///
//! Signature / Prototype
/// bool ImGui_ImplSDL3_ProcessEvent(const SDL_Event* event);
///
//! Core Definition
/// Feeds one SDL event into the Dear ImGui platform backend. The app still owns event dispatch and
/// global lifecycle handling.
//! Parameters and Return Value
/// Pass each received event. Use ImGui IO capture flags to arbitrate application input.
/// Returns whether the backend recognized the event. Recognition alone does not replace capture
/// policy.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.07] ImGui_ImplSDL3_NewFrame
/// Header / Library  <backends/imgui_impl_sdl3.h> · Dear ImGui SDL3 backend
///
//! Signature / Prototype
/// void ImGui_ImplSDL3_NewFrame();
///
//! Core Definition
/// Updates platform IO and timing for a frame.
//! Parameters and Return Value
/// Call once per frame before ImGui::NewFrame after polling input.
/// Returns void.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! SDL Renderer Backend

//! ================================================================
//! [4.03.08] ImGui_ImplSDLRenderer3_Init
/// Header / Library  <backends/imgui_impl_sdlrenderer3.h> · Dear ImGui renderer backend
///
//! Signature / Prototype
/// bool ImGui_ImplSDLRenderer3_Init(SDL_Renderer* renderer);
///
//! Core Definition
/// Registers the SDL_Renderer3 backend for the current context.
//! Parameters and Return Value
/// Supply a live SDL renderer and initialized context.
/// Returns bool. On success, later destroy the backend before the renderer.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.09] ImGui_ImplSDLRenderer3_RenderDrawData
/// Header / Library  <backends/imgui_impl_sdlrenderer3.h> · Dear ImGui renderer backend
///
//! Signature / Prototype
/// void ImGui_ImplSDLRenderer3_RenderDrawData(ImDrawData* draw_data, SDL_Renderer* renderer);
///
//! Core Definition
/// Submits ImGui's clip rectangles, textures and geometry through SDL's renderer.
//! Parameters and Return Value
/// Pass the current frame's draw data and matching SDL renderer. Compose after base drawing when
/// the GUI is an overlay.
/// Returns void. Present through SDL after the overlay call.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! Backend Frame and Shutdown

//! ================================================================
//! [4.03.10] ImGui_ImplSDLRenderer3_NewFrame
/// Header / Library  <backends/imgui_impl_sdlrenderer3.h> · Dear ImGui renderer backend
///
//! Signature / Prototype
/// void ImGui_ImplSDLRenderer3_NewFrame();
///
//! Core Definition
/// Performs per-frame setup for the renderer backend.
//! Parameters and Return Value
/// Call before ImGui::NewFrame with the backend and its renderer alive.
/// Returns void.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.11] ImGui_ImplSDLRenderer3_Shutdown
/// Header / Library  <backends/imgui_impl_sdlrenderer3.h> · Dear ImGui renderer backend
///
//! Signature / Prototype
/// void ImGui_ImplSDLRenderer3_Shutdown();
///
//! Core Definition
/// Releases backend-specific renderer state and associated resources.
//! Parameters and Return Value
/// Call once for a successful init, while the SDL renderer and context remain live.
/// Returns void.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.12] ImGui_ImplSDL3_Shutdown
/// Header / Library  <backends/imgui_impl_sdl3.h> · Dear ImGui SDL3 backend
///
//! Signature / Prototype
/// void ImGui_ImplSDL3_Shutdown();
///
//! Core Definition
/// Releases platform backend state.
//! Parameters and Return Value
/// Shut down after the final frame and before destroying the SDL window or context.
/// Returns void.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! Overlay Composition

//! ================================================================
//! [4.03.13] ImGui::Begin
/// Header / Library  <imgui.h> · Dear ImGui core and guide overlay
///
//! Signature / Prototype
/// bool Begin(const char* name, bool* p_open = NULL, ImGuiWindowFlags flags = 0);
///
//! Core Definition
/// Begins submitting an ImGui window. The return indicates whether its contents should be submitted
/// for this frame.
//! Parameters and Return Value
/// Supply a stable ID-bearing name, optional open state and window flags. Always pair Begin with
/// End.
/// Returns false for cases such as a collapsed window. End is still required.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.14] ImGui::End
/// Header / Library  <imgui.h> · Dear ImGui core and guide overlay
///
//! Signature / Prototype
/// void End();
///
//! Core Definition
/// Closes the current window submission scope.
//! Parameters and Return Value
/// Call once for every Begin on all branches.
/// Returns void. Unbalanced scopes violate frame invariants.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.15] ImGui::GetDrawData
/// Header / Library  <imgui.h> · Dear ImGui core and guide overlay
///
//! Signature / Prototype
/// ImDrawData* GetDrawData();
///
//! Core Definition
/// Returns current frame draw lists for a renderer backend.
//! Parameters and Return Value
/// Call after Render and before starting the next frame. Borrow the data.
/// Returns a pointer for the finalized frame, with validity determined by frame lifecycle.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp

//! ================================================================
//! [4.03.16] OverlayController
/// Header / Library  <imgui.h> · Dear ImGui core and guide overlay
///
//! Signature / Prototype
/// struct OverlayController;
///
//! Core Definition
/// Tracks visibility and submits immediate-mode widgets between frame boundaries. UI capture and
/// application commands are explicit.
//! Parameters and Return Value
/// Feed a hotkey or application command into toggle. Use main-thread state for widget construction.
/// Draw updates the overlay's open state and emits widgets when visible.
//# Complete example  Guide/Examples/imgui_overlay/main.cpp
