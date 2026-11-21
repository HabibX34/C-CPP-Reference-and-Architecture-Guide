# ============================================================================
# CMAKE GUIDE | OPTIONAL EXTERNAL DEPENDENCIES
# ============================================================================
if(NOT ENABLE_RENDERER OR SDL_MODE STREQUAL "NONE")
    return()
endif()

if(SDL_MODE STREQUAL "SYSTEM")
    # GLOBAL makes imported targets visible to sibling directories.
    find_package(SDL3 CONFIG REQUIRED GLOBAL)
elseif(SDL_MODE STREQUAL "BUNDLED")
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/SDL/CMakeLists.txt")
        message(FATAL_ERROR "Place SDL source in external/SDL before using BUNDLED.")
    endif()
    set(SDL_TESTS OFF CACHE BOOL "Build SDL tests")
    add_subdirectory(SDL EXCLUDE_FROM_ALL)
elseif(SDL_MODE STREQUAL "FETCH")
    include(FetchContent)
    set(SDL_TESTS OFF CACHE BOOL "Build SDL tests")
    FetchContent_Declare(SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.4.2
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(SDL3)
endif()

