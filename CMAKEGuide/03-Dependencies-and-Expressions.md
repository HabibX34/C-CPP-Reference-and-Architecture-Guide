# 6–7. External dependencies and generator expressions

## 6. Dependency management

### 6.1 Bundled source or Git submodule

~~~cmake
add_subdirectory(external/SDL EXCLUDE_FROM_ALL)
target_link_libraries(MyApp PRIVATE SDL3::SDL3)
~~~

### 6.2 Installed package

~~~cmake
find_package(SDL3 CONFIG REQUIRED)
find_package(Vulkan REQUIRED)
find_package(Threads REQUIRED)
target_link_libraries(MyApp PRIVATE SDL3::SDL3 Vulkan::Vulkan Threads::Threads)
~~~

Use CMAKE_PREFIX_PATH or the package-specific *_DIR variable for non-default installed locations. CONFIG mode locates a package's own config file; MODULE mode uses Find<Package>.cmake. Imported targets generally carry include paths, compile/link options and transitive dependencies.

| Command | Purpose |
|---|---|
| find_package() | Discover package |
| find_library() | Discover compiled library |
| find_path() | Find directory containing a file |
| find_file() | Find file |
| find_program() | Find executable |

~~~cmake
find_program(GIT_EXECUTABLE NAMES git REQUIRED)
find_library(MY_LIBRARY NAMES mylibrary REQUIRED)
find_path(MY_INCLUDE_DIR NAMES mylibrary.hpp REQUIRED)
~~~

### 6.3 FetchContent

~~~cmake
include(FetchContent)
FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3)
target_link_libraries(MyApp PRIVATE SDL3::SDL3)
~~~

| Method | Best use |
|---|---|
| add_subdirectory() | Bundled source, submodule |
| find_package() | Installed libraries/package managers |
| FetchContent | Retrieve source at configure time |
| ExternalProject_Add() | Independent configure/build/install at build time |

Choose exactly one approach for a given dependency. Pin release versions or preferably immutable commit hashes for reproducibility; shallow cloning may not work with arbitrary commit hashes. FetchContent can require internet access on first configuration. Avoid global flags/options that unintentionally affect dependencies.

## 7. Generator expressions

Generator expressions evaluate in generation/build-system contexts rather than ordinary configure-time variable expansion. Syntax: $<expression>.

~~~cmake
target_compile_definitions(Core PRIVATE
    $<$<CONFIG:Debug>:DEBUG_MODE>
    $<$<CONFIG:Release>:RELEASE_MODE>
    $<$<PLATFORM_ID:Windows>:PLATFORM_WINDOWS>
    $<$<PLATFORM_ID:Linux>:PLATFORM_LINUX>
    $<$<PLATFORM_ID:Darwin>:PLATFORM_MACOS>
)
target_compile_options(Core PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    "$<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall;-Wextra>"
)
~~~

| Expression | Meaning |
|---|---|
| $<CONFIG:Debug> | True for Debug |
| $<CONFIG:Release> | True for Release |
| $<PLATFORM_ID:Windows> | Windows target |
| $<CXX_COMPILER_ID:GNU> | GNU compiler |
| $<BOOL:VALUE> | Boolean conversion |
| $<TARGET_FILE:App> | Full binary path |
| $<TARGET_FILE_DIR:App> | Binary directory |
| $<BUILD_INTERFACE:...> | Build-tree usage requirement |
| $<INSTALL_INTERFACE:...> | Installed usage requirement |

~~~cmake
target_include_directories(Core PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:include>"
)
~~~

Use a relative install include directory for relocatable exported packages. Do not encode your machine's absolute dependency paths into installed interfaces. Quote expressions containing spaces or semicolons so CMake does not split them before evaluation.

[Back to index](README.md)

