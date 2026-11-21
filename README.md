# C and C++ Reference and Architecture Guide

Read the guide directly in C++ source files, then build the examples as separate programs. The source edition covers all 585 indexed entries from [the Word guide](Docs/C_and_CPP_Reference_Complete.docx).

Open [the clickable guide index](Guide/README.md) or [Guide/00-Index.cpp](Guide/00-Index.cpp) for the complete index. Search a stable ID such as `3.01.17` in the editor to find its reference and example.

## Comment colors

The workspace recommends Better Comments and defines three tags. Install the recommended extension in VS Code and reload the window to enable its decorations.

| Marker | Purpose | Theme color |
| --- | --- | --- |
| `//!` | Headings, lifecycle rules and important contracts | Information color |
| `///` | Definitions, parameters, ownership and error details | Editor foreground |
| `//#` | Worked examples and source paths | Green chart color |

The markers are ordinary C/C++ comments. Their display settings are in [.vscode/settings.json](.vscode/settings.json).

## Reading order

| Domain | Architecture notes |
| --- | --- |
| C and C++ foundations | [Open source](Guide/1-Basic-C-and-CPP-Functionality/00-Architecture.cpp) |
| System programming and OS internals | [Open source](Guide/2-System-Programming-and-OS-Internals/00-Architecture.cpp) |
| Shell integration and shortcut engine | [Open source](Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/00-Architecture.cpp) |
| GUI development and SDL3 | [Open source](Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/00-Architecture.cpp) |
| AI inference and native model runtimes | [Open source](Guide/5-AI-Inference-and-Native-llama-cpp-Integration/00-Architecture.cpp) |
| Models and training from scratch | [Open source](Guide/6-AI-Models-from-Scratch/00-Architecture.cpp) |
| GPU compute and GUI integration | [Open source](Guide/7-GPU-Computing-for-AI-and-GUI/00-Architecture.cpp) |

All 585 entries have their own nested folder, `Reference.cpp`, and a complete example. Every dotted ID adds a folder level: for example, `7` contains `7.02`, which contains `7.02.03-cudaMalloc`. The 37 topic folders have an overview and a clickable index. Later-domain programs include full setup and cleanup, synchronized from 38 maintained workflows in `Guide/Examples`.

Start with [the adapted language lessons](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics) for variables, control flow, pointers and functions.

## Build and run

Use CMake 3.24 or newer with a C++20 toolchain. C++23 examples use the newer standard and are enabled when the selected standard library supplies their features.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

Build one lesson or indexed example by its stable target name. `GUIDE_INDEX_ID` can select one later-domain listing at configuration time; SDK-dependent entries also require their dependency switch.

```sh
cmake --build build --config Release --target guide_basic_02_Variables
cmake --build build --config Release --target guide_1_02_08
cmake --build build --config Release --target guide_7_01_05
```

With a single-configuration generator, executables are in `build/Guide/`. Visual Studio normally places them in `build/Guide/Release/` for the command above. Run each listing separately because each program owns its own `main`.

CTest supplies input and scratch directories for examples that need them. C11 translation units use `.c`. Metal and AppKit examples use Objective-C++ `.mm`, and CUDA kernels use `.cu`.

Optional GUI, GPU and model dependencies are enabled explicitly. See [the worked example catalog](Guide/Examples/README.md) for options and commands. CMake reports skipped library features during configuration.

## Original source mapping

The repository contains `UnSorted/1-BP`. That is the folder used for these 22 adapted lessons. The requested spelling `unsorted/1-BS` was absent from the inspected tree. Each adapted file records its original path.

| Original source | Adapted C++20 lesson |
| --- | --- |
| [UnSorted/1-BP/1-Basic/basic.cPP](UnSorted/1-BP/1-Basic/basic.cPP) | [Program structure and console output](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/01-Hello-World.cpp) |
| [UnSorted/1-BP/2-Basic/1-Variables.cPP](UnSorted/1-BP/2-Basic/1-Variables.cPP) | [Variables const and type deduction](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/02-Variables.cpp) |
| [UnSorted/1-BP/2-Basic/2-data_types.cpp](UnSorted/1-BP/2-Basic/2-data_types.cpp) | [Numeric character text and Boolean types](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/03-Data-Types.cpp) |
| [UnSorted/1-BP/2-Basic/3-operators.c++](UnSorted/1-BP/2-Basic/3-operators.c++) | [Arithmetic and mathematical functions](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/04-Arithmetic.cpp) |
| [UnSorted/1-BP/2-Basic/4-combining_operators.Cc](UnSorted/1-BP/2-Basic/4-combining_operators.Cc) | [Comparisons and ordering](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/05-Comparisons.cpp) |
| [UnSorted/1-BP/3-loop_conditions/1-Simple_IO.cc](UnSorted/1-BP/3-loop_conditions/1-Simple_IO.cc) | [Formatted input and line input](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/06-Console-Input.cpp) |
| [UnSorted/1-BP/3-loop_conditions/2-if_Conditional.CpP](UnSorted/1-BP/3-loop_conditions/2-if_Conditional.CpP) | [If else switch and the conditional operator](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/07-Conditions.cpp) |
| [UnSorted/1-BP/3-loop_conditions/3-Logical_operators.cPp](UnSorted/1-BP/3-loop_conditions/3-Logical_operators.cPp) | [Boolean logic and short circuiting](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/08-Logical-Operators.cpp) |
| [UnSorted/1-BP/3-loop_conditions/4-While_loops.CpP](UnSorted/1-BP/3-loop_conditions/4-While_loops.CpP) | [While do while and explicit termination](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/09-While-Loops.cpp) |
| [UnSorted/1-BP/3-loop_conditions/5-For_loops.CPp](UnSorted/1-BP/3-loop_conditions/5-For_loops.CPp) | [For loops break and continue](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/10-For-Loops.cpp) |
| [UnSorted/1-BP/3-loop_conditions/6-pointers.Cpp](UnSorted/1-BP/3-loop_conditions/6-pointers.Cpp) | [Addresses pointers and dynamic ownership](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/11-Pointers.cpp) |
| [UnSorted/1-BP/4-Functions/1-Functions.cpp](UnSorted/1-BP/4-Functions/1-Functions.cpp) | [Declarations definitions and calls](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/12-Function-Structure.cpp) |
| [UnSorted/1-BP/4-Functions/2-Functions_void.cpp](UnSorted/1-BP/4-Functions/2-Functions_void.cpp) | [Functions returning void](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/13-Void-Functions.cpp) |
| [UnSorted/1-BP/4-Functions/3-Functions_retrun.CpP](UnSorted/1-BP/4-Functions/3-Functions_retrun.CpP) | [Returning values](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/14-Return-Values.cpp) |
| [UnSorted/1-BP/4-Functions/4-Functions_Parameters.Cpp](UnSorted/1-BP/4-Functions/4-Functions_Parameters.Cpp) | [Passing named arguments to a function](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/15-Parameters.cpp) |
| [UnSorted/1-BP/4-Functions/5-Functions_overloaded.cpp](UnSorted/1-BP/4-Functions/5-Functions_overloaded.cpp) | [Function overloads](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/16-Overloads.cpp) |
| [UnSorted/1-BP/4-Functions/6-Scope.CpP](UnSorted/1-BP/4-Functions/6-Scope.CpP) | [Global local and nested scope](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/17-Scope.cpp) |
| [UnSorted/1-BP/4-Functions/7-passing.cpp](UnSorted/1-BP/4-Functions/7-passing.cpp) | [Value reference and pointer parameters](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/18-Value-Reference-Pointer.cpp) |
| [UnSorted/1-BP/4-Functions/8-const_parameter.cpp](UnSorted/1-BP/4-Functions/8-const_parameter.cpp) | [Const value and reference parameters](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/19-Const-Parameters.cpp) |
| [UnSorted/1-BP/4-Functions/9-recursion.cpp](UnSorted/1-BP/4-Functions/9-recursion.cpp) | [Recursive calls and base cases](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/20-Recursion.cpp) |
| [UnSorted/1-BP/4-Functions/10-templates.cpp](UnSorted/1-BP/4-Functions/10-templates.cpp) | [Generic functions and mixed argument types](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/21-Function-Templates.cpp) |
| [UnSorted/1-BP/4-Functions/11-line.cpp](UnSorted/1-BP/4-Functions/11-line.cpp) | [Inline definitions and lambda expressions](Guide/1-Basic-C-and-CPP-Functionality/00-Language-Basics/22-Inline-and-Lambdas.cpp) |

The adaptations correct the conditional branch order, the newline left between formatted input and line input, the unbounded loop, the missing direct string header, the reference/pointer explanation and the claim that `inline` forces code substitution.

## Validation

The reorganized Linux Release build passed **389 CTest cases** with GCC 14.2 and no compiler warnings. These cover the adapted lessons, foundation programs, independently built later-domain listings, CPU training, plugin loading, shell fixture lifecycle, three focused additional examples and the index audit.

The audit checks every ID and title against the Word document, every numeric parent folder, all navigation links, local includes and executable code evidence. Generated later-domain programs are compared with their maintained workflow source while preserving code and string literals.

Indexed examples for SDL3 3.4.2, Dear ImGui 1.92.5, llama.cpp v0.9.0, ONNX Runtime 1.22, Vulkan 1.3 and SDL GPU passed header-based syntax checks. The selected HTTP and ONNX index targets also configured and built through CMake: HTTP passed a fragmented loopback SSE fixture, and ONNX passed CPU Run and I/O binding against an Identity model.

Native Windows, macOS, CUDA and desktop display behavior still require execution on their listed targets. The default POSIX IPC test uses pipe/FIFO/readiness mode. Set `GUIDE_TEST_LOCAL_IPC=ON` on a host that permits Unix sockets and shared memory to exercise the full IPC path. The verification host denied Unix-domain socket
creation when this optional test was enabled.

The models-from-scratch examples use small deterministic fixtures. The Transformer trains every parameter, restores a checkpoint and checks an expected continuation. The GPU ownership fixture uses a CPU executor to test lifetimes before a native backend.

## Maintaining the index

The catalog in [Guide/guide-index.json](Guide/guide-index.json) records all IDs and exact parent paths. Edit a maintained later-domain workflow under `Guide/Examples`, then run `python tools/update_guide.py` to refresh the full per-entry source listings. Run `python tools/update_guide.py --check` to verify every ID, local link, relative include and generated program against its maintained implementation. Foundation programs are maintained directly in their indexed folders.
