# CMake Reference and Architecture Guide

Modern, target-based CMake for multi-module C and C++ projects. Baseline: CMake 3.25, C17 and C++23 (with a compiler that supports the features used). Works with Ninja, Makefiles and multi-configuration generators such as Visual Studio and Xcode.

## Contents

| Chapter | Reference |
|---|---|
| 1–3 | [Project initialization, target commands, library types, visibility and multi-file projects](01-Project-and-Targets.md) |
| 4–5 | [Variables, scopes, output paths, conditions, loops and functions](02-Language-and-Variables.md) |
| 6–7 | [External dependencies and generator expressions](03-Dependencies-and-Expressions.md) |
| 8–9, 13 | [Terminal commands, configurations and CTest](04-Terminal-and-Testing.md) |
| 10–11 | [File operations, generated files and custom build tasks](05-Files-and-Automation.md) |
| 12, 14 | [Complete multi-CMake project and presets](example/README.md) |
| 15–16 | [Modern CMake rules, cheat sheet and official references](06-Cheat-Sheet.md) |

## Daily workflow

From the repository root, configure the standalone example (Ninja and a C++23 compiler required):

~~~powershell
cmake -S CMAKEGuide/example -B CMAKEGuide/example/build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build CMAKEGuide/example/build/debug --parallel
ctest --test-dir CMAKEGuide/example/build/debug --output-on-failure
cmake --install CMAKEGuide/example/build/debug --prefix CMAKEGuide/example/install
~~~

Or enter the example directory and use presets:

~~~powershell
cd CMAKEGuide/example
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
~~~

The example builds without downloading dependencies by default. Optional SDL3 integration demonstrates installed, bundled and fetched dependency modes. The repository's root CMake configuration is independent of this example.

