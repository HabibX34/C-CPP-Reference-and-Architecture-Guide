# ============================================================================
# CMAKE GUIDE | RENDERER STATIC LIBRARY
# ============================================================================
add_library(Renderer STATIC)
add_library(MyProject::Renderer ALIAS Renderer)
target_sources(Renderer PRIVATE src/renderer.cpp)
target_include_directories(Renderer PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(Renderer
    PUBLIC MyProject::Options MyProject::Core
    PRIVATE MyProject::Warnings
)
if(TARGET SDL3::SDL3)
    target_link_libraries(Renderer PRIVATE SDL3::SDL3)
    target_compile_definitions(Renderer PRIVATE HAS_SDL=1)
else()
    target_compile_definitions(Renderer PRIVATE HAS_SDL=0)
endif()

