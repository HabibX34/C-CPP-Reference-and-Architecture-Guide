# ============================================================================
# CMAKE GUIDE | ROOT CONFIGURATION
# File: CMakeLists.txt
# ============================================================================
cmake_minimum_required(VERSION 3.25)
project(MyProject VERSION 1.0.0 LANGUAGES C CXX)

# Language requirements for targets created below.
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Centralized output directories.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

option(ENABLE_LOGGING "Enable logging" ON)
option(ENABLE_RENDERER "Build renderer" ON)
set(SDL_MODE NONE CACHE STRING "SDL dependency mode: NONE, SYSTEM, FETCH, BUNDLED")
set_property(CACHE SDL_MODE PROPERTY STRINGS NONE SYSTEM FETCH BUNDLED)
if(NOT SDL_MODE MATCHES "^(NONE|SYSTEM|FETCH|BUNDLED)$")
    message(FATAL_ERROR "Unsupported SDL_MODE: ${SDL_MODE}")
endif()

include(cmake/CompilerOptions.cmake)
include(CTest)

# Process dependencies before consumers.
add_subdirectory(external)
add_subdirectory(core)
if(ENABLE_RENDERER)
    add_subdirectory(renderer)
endif()
add_subdirectory(app)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

add_custom_target(print_information
    COMMAND "${CMAKE_COMMAND}" -E echo "Building ${PROJECT_NAME} ${PROJECT_VERSION}"
    VERBATIM
)

