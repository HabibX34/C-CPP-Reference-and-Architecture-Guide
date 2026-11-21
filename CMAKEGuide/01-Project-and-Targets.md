# 1–3. Project initialization, targets and multiple CMake files

CMake reads CMakeLists.txt, configures and generates a native build system (e.g. Ninja or Visual Studio), then delegates compilation/linking to that build system. Prefer an out-of-source build.

## 1. Project hierarchy

~~~text
MyProject/
├── CMakeLists.txt
├── CMakePresets.json
├── cmake/CompilerOptions.cmake
├── external/
│   ├── CMakeLists.txt
│   └── SDL/                 # optional bundled SDL source
├── core/
│   ├── CMakeLists.txt
│   ├── include/core.hpp
│   └── src/core.cpp
├── renderer/
│   ├── CMakeLists.txt
│   ├── include/renderer.hpp
│   └── src/renderer.cpp
├── app/
│   ├── CMakeLists.txt
│   └── main.cpp
└── tests/
    ├── CMakeLists.txt
    └── core_test.cpp
~~~

~~~mermaid
graph TD
  Root[Root CMakeLists.txt] --> External[external]
  Root --> Core[core]
  Root --> Renderer[renderer]
  Root --> App[app]
  Root --> Tests[tests]
~~~

## 2. Essential CMakeLists.txt commands

| Command | Purpose |
|---|---|
| cmake_minimum_required() | Sets minimum supported version and policies |
| project() | Project name, version, description and languages |
| set(), unset() | Set or remove a variable |
| option() | Boolean cache option |
| message() | Print status, warnings or errors |
| include() | Load another CMake script |
| add_subdirectory() | Process another directory's CMakeLists.txt |

~~~cmake
cmake_minimum_required(VERSION 3.25)
project(MyProject VERSION 1.0.0 DESCRIPTION "Modular C++ Project" LANGUAGES C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Ninja/Makefiles

option(BUILD_TESTING "Build project tests" ON)
option(ENABLE_LOGGING "Enable logging" ON)
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")

include(cmake/CompilerOptions.cmake)
add_subdirectory(external)
add_subdirectory(core)
add_subdirectory(renderer)
add_subdirectory(app)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
~~~

### 2.1 Target creation

| Command | Purpose |
|---|---|
| add_executable() | Create executable |
| add_library() | Create compiled or interface library |
| target_sources() | Add source files to an existing target |
| add_custom_target() | Create custom build task |
| add_custom_command() | Define build-time command |

~~~cmake
add_executable(MyApp main.cpp)
add_library(Core STATIC core.cpp)
add_library(Renderer SHARED renderer.cpp)
add_library(Math INTERFACE)
add_library(Utilities OBJECT utilities.cpp)
add_library(MyProject::Core ALIAS Core)
target_sources(Core PRIVATE memory.cpp engine.cpp)
~~~

| Type | Explanation | Typical output |
|---|---|---|
| STATIC | Archive of object files; required objects linked into consumer | .lib / .a |
| SHARED | Separate dynamically linked binary; Windows needs exported symbols | .dll + import library / .so / .dylib |
| INTERFACE | Usage requirements only, often header-only | No compiled archive |
| OBJECT | Reusable compiled object files | .obj / .o |
| ALIAS | Alternate name for an existing target | No additional output |

### 2.2 Target configuration

| Command | Purpose |
|---|---|
| target_link_libraries() | Link libraries and propagate usage requirements |
| target_include_directories() | Header search directories |
| target_compile_definitions() | Preprocessor macros |
| target_compile_options() | Compiler flags |
| target_compile_features() | Required language features |
| target_link_options() | Linker flags |
| set_target_properties() | Set named target properties |
| get_target_property() | Read target property |
| add_dependencies() | Explicit target-level build order (not linking) |

~~~cmake
add_library(Core STATIC src/core.cpp)
target_include_directories(Core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(Core PUBLIC cxx_std_23)
target_compile_definitions(Core PRIVATE CORE_INTERNAL_BUILD)
target_compile_options(Core PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    "$<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall;-Wextra>"
)
# SomeDependency must be defined or discovered if used as a CMake target.
# target_link_libraries(Core PRIVATE SomeDependency)
set_target_properties(Core PROPERTIES OUTPUT_NAME MyCore POSITION_INDEPENDENT_CODE ON)
get_target_property(CORE_TYPE Core TYPE)
message(STATUS "Core type: ${CORE_TYPE}")
~~~

### 2.3 PRIVATE, PUBLIC and INTERFACE

| Visibility | Applies to target itself | Applies to consumers |
|---|---|---|
| PRIVATE | Yes | No |
| PUBLIC | Yes | Yes |
| INTERFACE | No | Yes |

~~~cmake
target_include_directories(Core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_definitions(Core PRIVATE CORE_INTERNAL_BUILD)
add_library(Math INTERFACE)
target_include_directories(Math INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/math/include")
target_link_libraries(MyApp PRIVATE Core Math)
~~~

Use PUBLIC for requirements appearing in public headers, PRIVATE for implementation details, and INTERFACE for consumer-only requirements. For STATIC libraries, PRIVATE link dependencies can still propagate link-only requirements to resolve final symbols, but their compile usage requirements do not become public. A target must exist before applying target_* commands to it.

## 3. Multiple CMakeLists.txt files

~~~cmake
add_subdirectory(core)
add_subdirectory(renderer)
add_subdirectory(app)
# Optional separate binary directory:
# add_subdirectory(external/SDL "${CMAKE_BINARY_DIR}/SDL")
# Optional exclusion from default build:
# add_subdirectory(external/SDL EXCLUDE_FROM_ALL)
~~~

Each subdirectory is processed when encountered, inherits parent variables, and has its own directory and binary scope. Ordinary build targets are globally addressable; non-global imported targets and aliases to them can have narrower visibility.

~~~cmake
include(cmake/CompilerOptions.cmake)
include(GNUInstallDirs)
include(FetchContent)
include(CTest)
~~~

| add_subdirectory() | include() |
|---|---|
| Directory with CMakeLists.txt | Script or module |
| New directory scope | Current variable scope |
| Separate binary directory | No new binary directory |
| Modules and dependencies | Reusable options/functions |

Link across files (do not manually add archive paths):

~~~cmake
# core/CMakeLists.txt
add_library(Core STATIC src/core.cpp)
target_include_directories(Core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
add_library(MyProject::Core ALIAS Core)
~~~

~~~cmake
# app/CMakeLists.txt
add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE MyProject::Core)
~~~

CMake computes build order and transitive usage requirements. Use namespaced aliases for internal libraries and imported dependencies; misspelled namespaced targets produce an error instead of silently becoming linker flags.

[Back to index](README.md)

