//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.02] SDL3 Rendering and Resource Ownership
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Renderer Lifecycle

//! ================================================================
//! [4.02.01] SDL_CreateWindowAndRenderer
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_CreateWindowAndRenderer(const char* title, int width, int height, SDL_WindowFlags window_flags, SDL_Window** window, SDL_Renderer** renderer);
///
//! Core Definition
/// Creates a window and its default SDL renderer together. It offers a compact initialization path
/// for the common 2D case.
//! Parameters and Return Value
/// Pass a UTF-8 title, size, flags and output storage for both handles.
/// Returns bool. Own successful handles and destroy the renderer before the window.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.02.02] SDL_CreateRenderer
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_Renderer* SDL_CreateRenderer(SDL_Window* window, const char* name);
///
//! Core Definition
/// Creates the SDL rendering backend for an existing window. The optional name selects a driver.
//! Parameters and Return Value
/// Pass a live SDL window and a driver name or null for automatic selection.
/// Returns a renderer or null. Query errors immediately after failure.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.02.03] SDL_DestroyRenderer
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// void SDL_DestroyRenderer(SDL_Renderer* renderer);
///
//! Core Definition
/// Destroys a renderer and its rendering resources. Any previously retained dependent texture
/// pointers are invalid.
//! Parameters and Return Value
/// Call on the main thread. Release explicitly owned textures before destroying their renderer.
/// Returns void.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! Frames and Presentation

//! ================================================================
//! [4.02.04] SDL_SetRenderDrawColor
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_SetRenderDrawColor(SDL_Renderer* renderer, Uint8 r, Uint8 g, Uint8 b, Uint8 a);
///
//! Core Definition
/// Sets renderer state used by clear and primitive drawing operations. Color is passed in 8-bit
/// channels.
//! Parameters and Return Value
/// Pass a live renderer and red, green, blue and alpha channels.
/// Returns bool. Use a separate blend state where needed.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.02.05] SDL_RenderClear
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_RenderClear(SDL_Renderer* renderer);
///
//! Core Definition
/// Clears the current rendering target using the draw color. It applies to the whole target rather
/// than the current viewport region.
//! Parameters and Return Value
/// Pass an initialized renderer with the intended active target and draw color.
/// Returns bool. Check before adding later draw operations.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.02.06] SDL_RenderPresent
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_RenderPresent(SDL_Renderer* renderer);
///
//! Core Definition
/// Presents the completed render target for the window. The post-present backbuffer content must be
/// treated as invalid.
//! Parameters and Return Value
/// Call once for the frame after drawing all layers. Use the renderer's configured presentation
/// behavior.
/// Returns bool. An unchanged window can skip rendering until the next invalidation.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! Texture Lifecycle and Drawing

//! ================================================================
//! [4.02.07] SDL_CreateTexture
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// SDL_Texture* SDL_CreateTexture(SDL_Renderer* renderer, SDL_PixelFormat format, SDL_TextureAccess access, int w, int h);
///
//! Core Definition
/// Creates a texture bound to a renderer and its chosen backend. Access mode controls update and
/// target usage.
//! Parameters and Return Value
/// Pass a supported format, access mode and valid size. Keep resources within the backend limits.
/// Returns a texture or null. Destroy it through the corresponding SDL renderer thread.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.02.08] SDL_UpdateTexture
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_UpdateTexture(SDL_Texture* texture, const SDL_Rect* rect, const void* pixels, int pitch);
///
//! Core Definition
/// Transfers caller-provided pixels to a texture or subrectangle. Pitch is bytes per source row.
//! Parameters and Return Value
/// Pass a compatible format, valid region, source pointer and pitch. Use a deliberate upload path
/// for high-frequency updates.
/// Returns bool. The source must remain valid during the call.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.02.09] SDL_RenderTexture
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// bool SDL_RenderTexture(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_FRect* srcrect, const SDL_FRect* dstrect);
///
//! Core Definition
/// Queues a textured draw using optional floating-point source and destination rectangles.
//! Parameters and Return Value
/// Use a texture owned by the same renderer. Null rectangles select the documented full regions.
/// Returns bool. Visible output follows a successful presentation.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.02.10] SDL_DestroyTexture
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// void SDL_DestroyTexture(SDL_Texture* texture);
///
//! Core Definition
/// Releases an SDL texture. The texture remains a renderer-specific object throughout its lifetime.
//! Parameters and Return Value
/// Pass a valid owned texture on the required thread. Remove dependent draw references before
/// release.
/// Returns void.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! Frame Boundaries

//! ================================================================
//! [4.02.11] RenderBackend
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// struct RenderBackend;
///
//! Core Definition
/// Encapsulates one complete frame from clear through texture draw and present. The caller holds
/// the UI thread and window ownership.
//! Parameters and Return Value
/// Pass a WindowState with an initialized renderer and live texture. Separate rendering from state
/// changes and worker tasks.
/// Returns after presenting or throws a diagnosed SDL failure. Clear the dirty flag only after
/// success.
//# Complete example  Guide/Examples/sdl_window/main.cpp

//! ================================================================
//! [4.02.12] DirtyWindowPolicy
/// Header / Library  <SDL3/SDL.h> · SDL3::SDL3
///
//! Signature / Prototype
/// struct DirtyWindowPolicy;
///
//! Core Definition
/// Marks a window dirty when exposed, resized or otherwise invalidated. This is per-window state.
//! Parameters and Return Value
/// Feed window events and explicit model changes to the policy. Animated content needs scheduled
/// invalidation.
/// Dirty windows render once per iteration. Clean windows can wait for input.
//# Complete example  Guide/Examples/sdl_window/main.cpp
