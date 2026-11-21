# 12, 14. Complete modular CMake example

This standalone C17/C++23 project demonstrates target-based configuration, static libraries, aliases, INTERFACE compiler settings, optional SDL3 integration, generated headers, custom build commands, testing, installation and presets. No external dependencies are required by default.

~~~text
example/
├── CMakeLists.txt
├── CMakePresets.json
├── cmake/CompilerOptions.cmake
├── external/CMakeLists.txt
├── core/{CMakeLists.txt, config.hpp.in, include/core.hpp, src/core.cpp}
├── renderer/{CMakeLists.txt, include/renderer.hpp, src/renderer.cpp}
├── app/{CMakeLists.txt, main.cpp}
├── assets/info.txt
└── tests/{CMakeLists.txt, core_test.cpp}
~~~

~~~mermaid
graph TD
  Options --> Core
  Warnings --> Core
  Options --> Renderer
  Warnings --> Renderer
  Core --> Renderer
  SDL3[SDL3 optional] --> Renderer
  Core --> MyApp
  Renderer --> MyApp
  Core --> CoreTests
~~~

Arrows point from dependencies to consumers. Options and Warnings are INTERFACE targets also linked directly to the application as appropriate.

## Build and test

Run from this directory:

~~~powershell
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
cmake --install build/debug --prefix install
~~~

Expected executable output (default configuration): core value 42 and renderer value 84. The core test must return zero. Run build/debug/bin/MyApp.exe on Windows or ./build/debug/bin/MyApp on Linux/macOS. Multi-config generators can append a configuration directory.

~~~powershell
cmake --preset release
cmake --build --preset release
ctest --preset release
cmake --build --preset debug --target print_information
~~~

## Optional modules

~~~powershell
cmake -S . -B build/core-only -G Ninja -DENABLE_RENDERER=OFF
cmake --build build/core-only
cmake -S . -B build/sdl-installed -G Ninja -DSDL_MODE=SYSTEM
cmake -S . -B build/sdl-fetch -G Ninja -DSDL_MODE=FETCH
cmake -S . -B build/sdl-bundled -G Ninja -DSDL_MODE=BUNDLED
~~~

SDL_MODE=NONE (default) needs no external SDL. SYSTEM expects an installed SDL3 CMake package; optionally set SDL3_DIR or CMAKE_PREFIX_PATH. FETCH downloads SDL release-3.4.2 at configure time. BUNDLED expects SDL source under external/SDL/; supply it separately. If SDL is enabled the example prints its version, without opening a window. Deployment of shared SDL runtime libraries may require additional platform-specific install rules; the basic executable install rule alone is not a complete SDL distribution.

## Presets

The hidden base preset selects Ninja and common cache variables. Debug and Release inherit it, use separate binary directories and have matching build/test presets. The schema version 6 requires CMake 3.25. Use CMakeUserPresets.json for machine-local settings, not shared paths.

[Back to guide](../README.md)

