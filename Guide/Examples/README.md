# Worked examples

Configure optional modules from the repository root. Build the named target and run it with the input described below. The source comments describe ownership and failure behavior.

## Build options

| Option | Additional dependency |
| --- | --- |
| `GUIDE_BUILD_SDL3=ON` | SDL3 3.2 or newer, checked with 3.4.2 headers |
| `GUIDE_BUILD_IMGUI=ON` | SDL3 and Dear ImGui through `IMGUI_DIR` |
| `GUIDE_BUILD_QT6=ON` | Qt6 Widgets |
| `GUIDE_BUILD_HTTP=ON` | libcurl 7.85 or newer and nlohmann/json 3.11.3 or newer |
| `GUIDE_BUILD_LLAMA=ON` | llama.cpp v0.9.0 through `LLAMA_SOURCE` |
| `GUIDE_BUILD_ONNX=ON` | ONNX Runtime 1.22 through `ORT_ROOT` |
| `GUIDE_BUILD_VULKAN=ON` | Vulkan 1.3 SDK and compatible implementation |
| `GUIDE_BUILD_CUDA=ON` | NVIDIA CUDA runtime, cuBLAS and C++20 compiler |
| `GUIDE_BUILD_METAL=ON` | macOS Xcode tools, AppKit, Carbon, Metal and MPS |
| `GUIDE_BUILD_NATIVE_DESKTOP=ON` | Win32 desktop APIs on Windows or Xlib on Linux |
| `GUIDE_BUILD_PORTAL=ON` | Linux GlobalShortcuts portal and Qt6 DBus |

The ONNX switches `CCREF_CUDA`, `CCREF_DML` and `CCREF_COREML` require matching provider packages. The CPU fixture is the default. Enable MSVC C11 atomics with `GUIDE_ENABLE_MSVC_C11_ATOMICS=ON` on a supporting compiler.

```sh
cmake -S . -B build-http -DGUIDE_BUILD_HTTP=ON
cmake --build build-http --config Release --target http_infer
```

Supply dependencies outside normal search paths through `CMAKE_PREFIX_PATH` or the root variable named in the example's CMake file.

## Example catalog

| Source directory | Purpose | CMake target |
| --- | --- | --- |
| [stdlib_fs](stdlib_fs) | Portable filesystem traversal and publish | `guide_stdlib_fs` |
| [posix_files](posix_files) | Descriptor relative file access and durable publish | `guide_posix_files` |
| [win_files](win_files) | Win32 staged replacement and backup | `guide_win_files` |
| [posix_process](posix_process) | Native POSIX launch group and worker lifecycle | `guide_posix_process` |
| [win_proc](win_proc) | Win32 environment and native worker | `guide_win_proc` |
| [posix_ipc](posix_ipc) | POSIX pipes sockets mappings and readiness | `guide_posix_ipc` |
| [win_ipc](win_ipc) | Win32 overlapped named pipe and mapping | `guide_win_ipc` |
| [plugins](plugins) | Versioned C plugin and C++ loader | `guide_plugin_host` |
| [crt_pipes](crt_pipes) | Asynchronous wrapper for a one direction CRT pipe | `guide_crt_pipes` |
| [win_launch](win_launch) | Async Win32 subprocess runner and launch tests | `guide_win_launch` |
| [posix_spawn_pipes](posix_spawn_pipes) | Direct POSIX argv launch with redirected descriptors | `guide_posix_spawn_pipes` |
| [shortcut_model](shortcut_model) | Typed shortcut registry and reversible file transaction | `guide_shortcut_model` |
| [powershell_profile](powershell_profile) | Managed PowerShell profile function | `Run install.ps1` |
| [cmd_install](cmd_install) | Opt in per user CMD AutoRun and DOSKEY install | `guide_cmd_install` |
| [posix_rc](posix_rc) | Managed Bash and Zsh startup block | `Run install.sh` |
| [sdl_window](sdl_window) | SDL3 multiwindow render loop and dispatch | `windows_demo` |
| [imgui_overlay](imgui_overlay) | SDL3 and Dear ImGui overlay lifecycle | `overlay` |
| [win_tray](win_tray) | Win32 message loop tray and global hotkey | `guide_win_tray` |
| [qt_tray](qt_tray) | Qt6 tray and application shortcut | `qt_tray` |
| [x11_hotkey](x11_hotkey) | X11 passive global key grab | `guide_x11_hotkey` |
| [portal_hotkey](portal_hotkey) | XDG portal global shortcut session | `portal_demo` |
| [mac_tray](mac_tray) | AppKit menu bar item and Carbon hotkey | `guide_mac_tray` |
| [desktop_ports](desktop_ports) | Tray and shortcut fallback contract test | `guide_desktop_ports` |
| [http_inference](http_inference) | Bounded loopback inference and SSE framing | `http_infer` |
| [llama_native](llama_native) | Native GGUF chat and sampling loop | `native_generate` |
| [onnx_inference](onnx_inference) | ONNX C API and CPU or provider tensor execution | `onnx_infer` |
| [tensor_infer](tensor_infer) | Tensor lifetime and bounded inference admission | `guide_tensor_infer` |
| [cpu_tensor](cpu_tensor) | Scalar tensor operations and stable losses | `guide_cpu_tensor` |
| [autodiff](autodiff) | Reverse mode gradients optimizer and linear training | `guide_autodiff` |
| [dense_models](dense_models) | Regression logistic classification and XOR MLP | `guide_dense_models` |
| [vision](vision) | Tiny convolutional classifier and detection metrics | `guide_vision` |
| [language](language) | Byte BPE bigram LM and sampling | `guide_language` |
| [transformer](transformer) | Train and decode a tiny Transformer from scratch | `guide_transformer` |
| [gpu_core](gpu_core) | Compute and graphics resource contracts on a CPU fixture | `guide_gpu_core` |
| [cuda_gemm](cuda_gemm) | CUDA tiled GEMM and cuBLAS comparison | `guide_cuda_gemm` |
| [vulkan_gemm](vulkan_gemm) | Vulkan synchronization2 GEMM and WSI frame component | `vulkan_gemm` |
| [metal_gemm](metal_gemm) | Metal compute and MPS matrix comparison | `guide_metal_gemm` |
| [SDL_gpu](SDL_gpu) | SDL GPU compute buffer to presented geometry | `gpu_demo` |

## Portable filesystem traversal and publish

**Target environment**  Windows, Linux and macOS

A regular four-byte file is discovered and renamed, then the scratch tree is removed.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo new-scratch-directory
```

## Descriptor relative file access and durable publish

**Target environment**  Linux and macOS · local filesystem

The staged file becomes record.bin with bytes R001. Use a fresh private fixture directory.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
mkdir private-fixture
./demo private-fixture
```

## Win32 staged replacement and backup

**Target environment**  Windows · local volume

The target contains new and the backup contains old. A replacement failure can need path reconciliation.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cl /nologo /std:c++20 /EHsc /W4 /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0A00 main.cpp /Fe:demo.exe
demo.exe new-fixture-directory
```

## Native POSIX launch group and worker lifecycle

**Target environment**  Linux and macOS

The shell receives its environment, a native thread is joined, and the owned sleep group is signaled and reaped.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Win32 environment and native worker

**Target environment**  Windows

The worker writes its result, the parent waits, and the process-local test variable is removed.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cl /nologo /std:c++20 /EHsc /W4 /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0A00 main.cpp /Fe:demo.exe
demo.exe
```

## POSIX pipes sockets mappings and readiness

**Target environment**  Linux and macOS · short scratch path

The complete mode checks FIFO, socket frames and shared memory. Pipe-only checks fcntl, dup2 and poll with epoll or kqueue. Linux execution reached the socket test, which was restricted in the verification environment.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo new-ipc-dir
./demo new-pipe-dir pipe-only
```

## Win32 overlapped named pipe and mapping

**Target environment**  Windows

One overlapped read succeeds, a second is cancelled and drained, and a mapped view is checked.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cl /nologo /std:c++20 /EHsc /W4 /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0A00 main.cpp /Fe:demo.exe
demo.exe
```

## Versioned C plugin and C++ loader

**Target environment**  Windows, Linux and macOS · matching architecture

The host validates the exported table and reads 41. Use matching MSVC x64 outputs in the Windows recipe.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cc -std=c11 -fPIC -shared -DCCREF_PLUGIN_BUILD plugin.c -o plugin.so
c++ -std=c++20 host.cpp -ldl -o demo
./demo "$PWD/plugin.so"
# macOS: use -dynamiclib, plugin.dylib and omit -ldl
cl /nologo /TC /LD /DCCREF_PLUGIN_BUILD plugin.c /Fe:plugin.dll
cl /nologo /std:c++20 /EHsc host.cpp /Fe:demo.exe
demo.exe C:\absolute\path\plugin.dll
```

The root build creates both the shared plugin and its host. CTest passes the actual library path.

## Asynchronous wrapper for a one direction CRT pipe

**Target environment**  Windows console, Linux and macOS

A worker reads READY from fixed shell text and validates the command status.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Async Win32 subprocess runner and launch tests

**Target environment**  Windows 10 or newer · current SDK

The default test checks stdout, stderr, difficult argv quoting and Job timeout. The optional mode invokes the PowerShell installer in preview.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cl /nologo /std:c++20 /EHsc /W4 /DUNICODE /D_UNICODE /D_WIN32_WINNT=0x0A00 main.cpp /Fe:demo.exe
demo.exe
demo.exe ps-preview "C:\Path\pwsh.exe" install.ps1 C:\Dev C:\Temp\fixture.ps1
```

## Direct POSIX argv launch with redirected descriptors

**Target environment**  Linux and macOS

cat receives OK followed by EOF. Parent output draining ends and the child is reaped.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Typed shortcut registry and reversible file transaction

**Target environment**  Windows, Linux and macOS

A tagged scratch profile is published then restored to its original absent state.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo new-scratch-directory
```

## Managed PowerShell profile function

**Target environment**  Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS

Review the preview first. The script preserves unrelated UTF-8 text, validates syntax and makes a backup when replacing an existing profile. Use powershell.exe for Windows PowerShell 5.1.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
pwsh -NoProfile -File install.ps1 -Action Preview -Directory "<absolute-dir>"
# Test with -ProfilePath "<absolute-fixture.ps1>" before using the actual profile.
# Use -Action Install, then dot-source the fixture and call goto-proj.
# Use -Action Remove to delete the tagged block.
```

Use preview with a disposable profile or account first. Install and removal are explicit operator actions.

## Opt in per user CMD AutoRun and DOSKEY install

**Target environment**  Windows · interactive CMD

Place the macro file at the chosen path and use a disposable Windows user for the install test. Open a fresh interactive CMD after install and removal. cmd.exe /d bypasses AutoRun.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cl /nologo /std:c++20 /EHsc /W4 main.cpp advapi32.lib /Fe:demo.exe
demo.exe preview C:\Dev\Shortcuts\macros.txt
demo.exe install C:\Dev\Shortcuts\macros.txt
doskey /macros
demo.exe remove C:\Dev\Shortcuts\macros.txt
```

Use preview with a disposable profile or account first. Install and removal are explicit operator actions.

## Managed Bash and Zsh startup block

**Target environment**  Linux Bash and macOS Zsh or Bash

Create the fixture profile and target directory first. Reinstall is idempotent for the same data and removal restores the original lines.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
sh install.sh preview bash "/tmp/profile-fixture/.bashrc" "/tmp/project dir"
sh install.sh install bash "/tmp/profile-fixture/.bashrc" "/tmp/project dir"
bash --noprofile --rcfile "/tmp/profile-fixture/.bashrc" -ic "goto_proj; pwd"
sh install.sh remove bash "/tmp/profile-fixture/.bashrc" "/tmp/project dir"
# Zsh: use zsh as host, .zshrc as file, and ZDOTDIR=<fixture> zsh -ic.
```

Use preview with a disposable profile or account first. Install and removal are explicit operator actions.

## SDL3 multiwindow render loop and dispatch

**Target environment**  Windows, Linux and macOS · SDL3 3.2 or newer

Two windows draw a texture and respond independently to exposure, resize and close. Clean windows sleep.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cmake -S . -B build
cmake --build build --config Release
./build/windows_demo
```

## SDL3 and Dear ImGui overlay lifecycle

**Target environment**  Windows, Linux and macOS · SDL3 and pinned Dear ImGui source

F2 toggles the overlay. Stop the platform and renderer backends before destroying the SDL resources.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cmake -S . -B build -DIMGUI_DIR=/absolute/imgui
cmake --build build --config Release
./build/overlay
```

## Win32 message loop tray and global hotkey

**Target environment**  Windows · Explorer desktop session

Ctrl+Alt+G or tray activation toggles the window. Restart Explorer to exercise icon re-registration.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cl /nologo /std:c++20 /EHsc /DUNICODE /D_UNICODE main.cpp user32.lib shell32.lib /Fe:demo.exe
demo.exe
```

## Qt6 tray and application shortcut

**Target environment**  Windows, Linux and macOS · Qt Widgets

The tray offers Show and Quit where available. Ctrl+G is an application shortcut.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cmake -S . -B build
cmake --build build --config Release
./build/qt_tray
```

## X11 passive global key grab

**Target environment**  Linux · X11 session and Xlib development files

Press Ctrl+Alt+G with lock modifiers disabled. The sample releases the grab before exiting.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 main.cpp -lX11 -o demo
./demo
```

## XDG portal global shortcut session

**Target environment**  Linux desktop with GlobalShortcuts portal and Qt DBus

Accept the compositor prompt and activate the chosen shortcut. Unsupported or denied registration exits separately.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cmake -S . -B build
cmake --build build --config Release
./build/portal_demo
```

## AppKit menu bar item and Carbon hotkey

**Target environment**  macOS · Xcode command line tools and desktop session

The menu remains usable when the global shortcut is unavailable. Quit unregisters owned resources.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
clang++ -std=c++20 -fobjc-arc main.mm -framework AppKit -framework Carbon -o demo
./demo
```

## Tray and shortcut fallback contract test

**Target environment**  Windows, Linux and macOS

The normal window stays available when the tray and hotkey are unavailable, then activation reaches the application state.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Bounded loopback inference and SSE framing

**Target environment**  Windows, Linux and macOS · libcurl and nlohmann JSON

The standalone SSE test exercises chunk boundaries and rejection. The HTTP client needs a compatible local chat server.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cmake -S . -B build
cmake --build build --config Release
./build/test_sse
llama-server -m /absolute/model.gguf --host 127.0.0.1 --port 8080 --alias local
# In a second terminal:
./build/http_infer 8080 local "Explain a mutex in one sentence."
```

## Native GGUF chat and sampling loop

**Target environment**  Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model

Use an instruction model with a template supported by the pinned native helper. Output is bounded and model-dependent.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cmake -S . -B build -DLLAMA_SOURCE=/absolute/llama.cpp
cmake --build build --config Release
./build/native_generate /absolute/model.gguf "Explain a mutex."
```

## ONNX C API and CPU or provider tensor execution

**Target environment**  Windows, Linux and macOS · matching ONNX Runtime 1.22 package

The generated model returns its four input floats through normal Run and I/O binding. Provider flags require matching build exports, headers and runtime libraries.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
cmake -S . -B build -DORT_ROOT=/absolute/onnxruntime
cmake --build build --config Release
./build/make_fixture identity.onnx
./build/onnx_infer identity.onnx cpu
```

## Tensor lifetime and bounded inference admission

**Target environment**  Windows, Linux and macOS

The fixture checks shapes, bytes, buffer lifetime, manifests and a queue at capacity.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Scalar tensor operations and stable losses

**Target environment**  Windows, Linux and macOS

Checks a non-square product, a transposed view, stable logits and BCE at a large positive logit.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Reverse mode gradients optimizer and linear training

**Target environment**  Windows, Linux and macOS

Centered differences agree with analytic gradients. Training lowers held-out error and the parameters round-trip.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo linear-checkpoint.txt
```

## Regression logistic classification and XOR MLP

**Target environment**  Windows, Linux and macOS

The regression and classifier check fitted values. The MLP learns the complete XOR truth table.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Tiny convolutional classifier and detection metrics

**Target environment**  Windows, Linux and macOS

Convolution gradients agree with finite differences. The model classifies the held-out noisy patterns and the detection fixture checks AP.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Byte BPE bigram LM and sampling

**Target environment**  Windows, Linux and macOS

The tokenizer round-trips bytes, a held-out NLL is finite, and restricted samplers choose the expected token.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## Train and decode a tiny Transformer from scratch

**Target environment**  Windows, Linux and macOS

All trainable weights participate in reverse-mode optimization. The trained checkpoint lowers NLL and generates 2,3,0,1,2 after 0,1.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo transformer-checkpoint.txt
```

## Compute and graphics resource contracts on a CPU fixture

**Target environment**  Windows, Linux and macOS

The reference checks a matrix result, queue pressure, upload-slot retirement, stale resources and backend selection.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
c++ -std=c++20 -O2 -pthread main.cpp -o demo
./demo
```

## CUDA tiled GEMM and cuBLAS comparison

**Target environment**  Windows or Linux · NVIDIA GPU and compatible CUDA toolkit

The non-tile-aligned product matches the CPU for both GPU paths. The printed time covers the tiled kernel interval.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
nvcc -std=c++20 -O2 main.cu -lcublas -o cuda_gemm
./cuda_gemm
```

## Vulkan synchronization2 GEMM and WSI frame component

**Target environment**  Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test

The compute fixture compares a 5×3 by 3×7 product. The WSI component is compiled in the project and needs a host-created swapchain to exercise presentation.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
glslangValidator -V matmul.comp -o matmul.spv
cmake -S . -B build
cmake --build build --config Release
./build/vulkan_gemm matmul.spv
```

The compute executable is complete. The separate presentation component needs a host-created swapchain and recorded per-image commands as described in its source contract.

## Metal compute and MPS matrix comparison

**Target environment**  macOS · Xcode tools and compatible Metal/MPS device

The MSL kernel and MPS both match the CPU. The command buffer status and shared event are checked.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
clang++ -std=c++20 -fobjc-arc main.mm -framework Foundation -framework Metal -framework MetalPerformanceShaders -o demo
./demo
```

## SDL GPU compute buffer to presented geometry

**Target environment**  Windows and Linux Vulkan, or macOS Metal · SDL3 GPU support

A compute pass writes three vertex positions. A graphics pass consumes the same buffer and presents a colored triangle.

These commands run from this example's directory with its named companion files. Root builds place executables in the corresponding `build/Guide` directory or optional subdirectory.

```sh
glslangValidator -V demo.comp -o demo.comp.spv
glslangValidator -V demo.vert -o demo.vert.spv
glslangValidator -V demo.frag -o demo.frag.spv
cmake -S . -B build
cmake --build build --config Release
./build/gpu_demo vulkan .
# macOS: build and run ./build/gpu_demo metal . using demo.metal.
```

## Programs in indexed folders

Every entry in domains 2–7 also has a complete listing in its own ID folder, with required local helper headers and shader sources alongside it. These programs use the same platform and SDK options as the maintained workflows above. Their target names follow the index: `guide_7_02_03` is the `cudaMalloc` entry.

```sh
# Configure all available entry programs (the default).
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel

# Select one later-domain entry, keeping the common foundations and workflows available.
cmake -S . -B build-one -DGUIDE_INDEX_ID=7.01.05
cmake --build build-one --target guide_7_01_05

# A CUDA entry also requires the CUDA toolkit, cuBLAS and an NVIDIA GPU to run.
cmake -S . -B build-cuda -DGUIDE_INDEX_ID=7.02.03 -DGUIDE_BUILD_CUDA=ON
cmake --build build-cuda --target guide_7_02_03
```

Use `-DGUIDE_BUILD_INDEX_EXAMPLES=OFF` to build only the foundations and the 38 maintained workflows. Requesting an unavailable `GUIDE_INDEX_ID` produces a configuration error with the required platform/SDK guidance. Linux-only epoll and macOS/BSD kqueue targets are selected by the host rather than silently testing a different OS branch.

The PowerShell and POSIX-startup `Example.cpp` programs display their exact native script companions. They do not run an installer during CTest. Run `Example.ps1` or `Example.sh` with the arguments documented above to study the shell behavior. A `Set-Alias` session example is enabled explicitly with `-SessionAlias`; dot-source it to retain the alias in the current shell.

Three additional CPU programs isolate rectangular matrix multiplication, numerically stable softmax and every two-chunk SSE split point. Their targets are `guide_extra_rectangular_matmul`, `guide_extra_stable_softmax` and `guide_extra_fragmented_sse`.
