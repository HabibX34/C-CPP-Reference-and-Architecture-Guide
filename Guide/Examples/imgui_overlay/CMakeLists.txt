cmake_minimum_required(VERSION 3.20)
project(reference_overlay LANGUAGES CXX)
find_package(SDL3 3.2 CONFIG REQUIRED)
set(IMGUI_DIR "" CACHE PATH "Path to a pinned Dear ImGui checkout")
if(NOT EXISTS "${IMGUI_DIR}/imgui.h")
  message(FATAL_ERROR "Set IMGUI_DIR")
endif()
add_executable(overlay main.cpp
  "${IMGUI_DIR}/imgui.cpp" "${IMGUI_DIR}/imgui_draw.cpp"
  "${IMGUI_DIR}/imgui_tables.cpp" "${IMGUI_DIR}/imgui_widgets.cpp"
  "${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
  "${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp")
target_compile_features(overlay PRIVATE cxx_std_20)
target_include_directories(overlay PRIVATE "${IMGUI_DIR}")
target_link_libraries(overlay PRIVATE SDL3::SDL3)
