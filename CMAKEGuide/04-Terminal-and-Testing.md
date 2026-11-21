# 8–9, 13. Terminal commands, configurations and testing

Run from a project source directory unless using explicit paths. Configure and generate first, then build, test and optionally install.

## 8.1 Configure commands

~~~powershell
cmake --version
cmake -S . -B build
cmake -S . -B build/ninja -G Ninja
cmake -S . -B build/mingw -G "MinGW Makefiles"
cmake -S . -B build/vs -G "Visual Studio 17 2022" -A x64
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake -S . -B build -DBUILD_TESTING=ON
cmake -S . -B build/gcc -G Ninja -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=install
cmake --fresh -S . -B build
~~~

Use separate build directories when switching compiler/generator. Ninja and command-line compiler tools must be available; Visual Studio generator requires the corresponding installation. --fresh removes the CMake cache and associated CMakeFiles directory, not necessarily all prior build artifacts.

| Argument | Meaning |
|---|---|
| -S | Source directory |
| -B | Binary directory |
| -G | Generator |
| -D | Set cache entry |
| -U | Unset matching cache entries |
| -A | Architecture on supported generator |
| -T | Toolset on supported generator |
| -C | Initial cache script |
| --fresh | Reset configuration cache |
| --toolchain | Select toolchain file |

## 8.2 Build

~~~powershell
cmake --build build
cmake --build build --parallel
cmake --build build --parallel 8
cmake --build build --target Core
cmake --build build --target Core Renderer
cmake --build build --target MyApp
cmake --build build/vs --config Debug
cmake --build build/vs --config Release
cmake --build build --verbose
cmake --build build --target clean
cmake --build build --clean-first
cmake --build build --target help
~~~

The help target is generator-dependent (e.g. Ninja/Makefiles). Build targets must exist in the configured project. Use --config for multi-config generators.

## 8.3 Install

~~~powershell
cmake --install build
cmake --install build/vs --config Release
cmake --install build --prefix ./install
cmake --install build --verbose
~~~

Install executes install() rules; it does not compile missing binaries automatically. Build first.

## 8.4 Diagnostics

~~~powershell
cmake -LAH -N build
cmake -S . -B build --trace
cmake -S . -B build --trace-expand
cmake -S . -B build --trace-source=core/CMakeLists.txt
cmake -S . -B build --debug-find
cmake -S . -B build -Wdev
cmake -S . -B build --graphviz=dependencies.dot
cmake --help
cmake --help-command target_link_libraries
cmake --help-variable CMAKE_SOURCE_DIR
cmake --help-command-list
cmake --help-variable-list
~~~

## 9. Build configurations

| Configuration | Typical optimization | Debug symbols | Purpose |
|---|---|---|---|
| Debug | Low/off | Yes | Development |
| Release | High | Usually no | Production |
| RelWithDebInfo | Enabled | Yes | Profiling/debugging |
| MinSizeRel | Size optimized | Usually no | Small binaries |

Exact flags are toolchain-dependent. Single-config generators (Ninja, Unix Makefiles, MinGW Makefiles) select configuration at configure time:

~~~powershell
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --parallel
~~~

Multi-config generators (Visual Studio, Xcode, Ninja Multi-Config) select at build/test/install time:

~~~powershell
cmake -S . -B build/multi -G "Ninja Multi-Config"
cmake --build build/multi --config Debug
cmake --build build/multi --config Release
ctest --test-dir build/multi -C Release --output-on-failure
cmake --install build/multi --config Release --prefix install
~~~

## 13. Testing with CTest

~~~cmake
# Root CMakeLists.txt
include(CTest) # defines BUILD_TESTING and enables testing if ON
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

# tests/CMakeLists.txt
add_executable(CoreTests core_test.cpp)
target_link_libraries(CoreTests PRIVATE MyProject::Core)
add_test(NAME Core.Test COMMAND CoreTests)
set_tests_properties(Core.Test PROPERTIES TIMEOUT 30)
~~~

~~~powershell
cmake --build build
ctest --test-dir build
ctest --test-dir build --output-on-failure
ctest --test-dir build -V
ctest --test-dir build -N
ctest --test-dir build -R Core
ctest --test-dir build -j 8
ctest --test-dir build --rerun-failed
ctest --test-dir build/vs -C Release --output-on-failure
~~~

Tests pass if the process returns zero; use explicit failure checks or a test framework, not only assert(), which may be disabled in Release.

## Presets

See [complete CMakePresets.json](example/CMakePresets.json). Run from example/:

~~~powershell
cmake --list-presets
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
cmake --preset release
cmake --build --preset release
ctest --preset release
~~~

[Back to index](README.md)

