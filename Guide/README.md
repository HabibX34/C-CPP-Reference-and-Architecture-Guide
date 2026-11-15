# Guide index

Folders follow the dotted IDs: every prefix is a directory, and each complete ID has its own reference and complete program. The padding in IDs such as `1.01.01` preserves the original document numbering.

| Domain | Open |
| --- | --- |
| 1. Basic C/C++ Functionality | [Browse](1-Basic-C-and-CPP-Functionality/README.md) |
| 2. System Programming and OS Internals | [Browse](2-System-Programming-and-OS-Internals/README.md) |
| 3. CMD PowerShell and Cross Platform Shortcut Engine | [Browse](3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/README.md) |
| 4. GUI Development SDL3 and Native Desktop Integration | [Browse](4-GUI-Development-SDL3-and-Native-Desktop-Integration/README.md) |
| 5. AI Inference and Native llama cpp Integration | [Browse](5-AI-Inference-and-Native-llama-cpp-Integration/README.md) |
| 6. AI Models from Scratch | [Browse](6-AI-Models-from-Scratch/README.md) |
| 7. GPU Computing for AI and GUI | [Browse](7-GPU-Computing-for-AI-and-GUI/README.md) |

Use [00-Index.cpp](00-Index.cpp) for the editor index and [guide-index.json](guide-index.json) for machine-readable IDs, paths and platform requirements. Each entry’s `Reference.cpp` links to its example.

Build an entry with `cmake --build build --target guide_7_01_05`, or select one later-domain entry during configuration with `-DGUIDE_INDEX_ID=7.01.05`. Optional SDK examples still require the switches in [Examples/README.md](Examples/README.md).

Each later-domain listing retains its full workflow so resource setup and cleanup are visible together. Edit the maintained workflow in `Examples/`, then run `python tools/update_guide.py` to synchronize those complete listings. Foundation sources live directly in their indexed entry folders. Native C11, CUDA, Objective-C++ and shell examples retain the file extension required by their toolchain.
