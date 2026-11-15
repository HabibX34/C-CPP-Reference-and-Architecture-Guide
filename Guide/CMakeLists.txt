include(cmake/Examples.cmake)

add_library(guide_reference OBJECT
    "00-Index.cpp"
    "00-Comparison-Tables.cpp"
    "01-Foundations/00-Architecture.cpp"
    "02-System-Programming/00-Architecture.cpp"
    "03-Shell-and-Shortcuts/00-Architecture.cpp"
    "04-GUI-and-SDL3/00-Architecture.cpp"
    "05-AI-Inference/00-Architecture.cpp"
    "06-AI-from-Scratch/00-Architecture.cpp"
    "07-GPU-Computing/00-Architecture.cpp"
    "01-Foundations/01-IO-Streams-and-Formatting.cpp"
    "01-Foundations/02-Memory-and-Pointers.cpp"
    "01-Foundations/03-Containers-and-Views.cpp"
    "01-Foundations/04-Iterators-and-Algorithms.cpp"
    "01-Foundations/05-Templates-and-Generic-Programming.cpp"
    "01-Foundations/06-Concurrency-and-Time.cpp"
    "01-Foundations/07-Types-Errors-and-C11.cpp"
    "02-System-Programming/01-Filesystem-and-Durable-Storage.cpp"
    "02-System-Programming/02-Processes-Threads-and-Cancellation.cpp"
    "02-System-Programming/03-IPC-and-Event-Multiplexing.cpp"
    "02-System-Programming/04-Dynamic-Libraries-Packaging-and-ABI.cpp"
    "03-Shell-and-Shortcuts/01-Subprocess-Launch-and-Capture.cpp"
    "03-Shell-and-Shortcuts/02-Shortcut-Model-and-Install-Lifecycle.cpp"
    "03-Shell-and-Shortcuts/03-PowerShell-Profiles-and-Function-Dispatch.cpp"
    "03-Shell-and-Shortcuts/04-CMD-AutoRun-and-DOSKEY.cpp"
    "03-Shell-and-Shortcuts/05-Linux-and-macOS-Shell-Startup.cpp"
    "04-GUI-and-SDL3/01-SDL3-Lifecycle-and-Event-Loop.cpp"
    "04-GUI-and-SDL3/02-SDL3-Rendering-and-Resource-Ownership.cpp"
    "04-GUI-and-SDL3/03-Dear-ImGui-Immediate-Mode.cpp"
    "04-GUI-and-SDL3/04-Win32-Window-Procedure-Tray-and-Hotkeys.cpp"
    "04-GUI-and-SDL3/05-Qt6-and-Native-Desktop-Differences.cpp"
    "05-AI-Inference/01-Local-HTTP-and-Streaming.cpp"
    "05-AI-Inference/02-llama-cpp-Native-Model-and-Context.cpp"
    "05-AI-Inference/03-ONNX-Runtime-C-and-C-Bindings.cpp"
    "05-AI-Inference/04-Tensor-Memory-and-Deployment.cpp"
    "06-AI-from-Scratch/01-Tensor-and-Numeric-Foundation.cpp"
    "06-AI-from-Scratch/02-Training-and-Automatic-Differentiation.cpp"
    "06-AI-from-Scratch/03-Linear-Models-and-Deep-Networks.cpp"
    "06-AI-from-Scratch/04-Computer-Vision.cpp"
    "06-AI-from-Scratch/05-Language-Models-and-Tokenizers.cpp"
    "06-AI-from-Scratch/06-Transformers-and-Small-LLMs.cpp"
    "07-GPU-Computing/01-GPU-Execution-and-Memory.cpp"
    "07-GPU-Computing/02-CUDA-Runtime-and-cuBLAS-on-NVIDIA.cpp"
    "07-GPU-Computing/03-Vulkan-Compute-on-Windows-and-Linux.cpp"
    "07-GPU-Computing/04-Metal-Compute-on-macOS.cpp"
    "07-GPU-Computing/05-SDL-GPU-and-Render-Interop.cpp"
    "07-GPU-Computing/06-Integrated-AI-and-GUI-Architecture.cpp"
)

guide_example(guide_basic_01_Hello_World 20 "01-Foundations/00-Language-Basics/01-Hello-World.cpp")
guide_test(guide_basic_01_Hello_World)

guide_example(guide_basic_02_Variables 20 "01-Foundations/00-Language-Basics/02-Variables.cpp")
guide_test(guide_basic_02_Variables)

guide_example(guide_basic_03_Data_Types 20 "01-Foundations/00-Language-Basics/03-Data-Types.cpp")
guide_test(guide_basic_03_Data_Types)

guide_example(guide_basic_04_Arithmetic 20 "01-Foundations/00-Language-Basics/04-Arithmetic.cpp")
guide_test(guide_basic_04_Arithmetic)

guide_example(guide_basic_05_Comparisons 20 "01-Foundations/00-Language-Basics/05-Comparisons.cpp")
guide_test(guide_basic_05_Comparisons)

guide_example(guide_basic_06_Console_Input 20 "01-Foundations/00-Language-Basics/06-Console-Input.cpp")
guide_test(guide_basic_06_Console_Input)

guide_example(guide_basic_07_Conditions 20 "01-Foundations/00-Language-Basics/07-Conditions.cpp")
guide_test(guide_basic_07_Conditions)

guide_example(guide_basic_08_Logical_Operators 20 "01-Foundations/00-Language-Basics/08-Logical-Operators.cpp")
guide_test(guide_basic_08_Logical_Operators)

guide_example(guide_basic_09_While_Loops 20 "01-Foundations/00-Language-Basics/09-While-Loops.cpp")
guide_test(guide_basic_09_While_Loops)

guide_example(guide_basic_10_For_Loops 20 "01-Foundations/00-Language-Basics/10-For-Loops.cpp")
guide_test(guide_basic_10_For_Loops)

guide_example(guide_basic_11_Pointers 20 "01-Foundations/00-Language-Basics/11-Pointers.cpp")
guide_test(guide_basic_11_Pointers)

guide_example(guide_basic_12_Function_Structure 20 "01-Foundations/00-Language-Basics/12-Function-Structure.cpp")
guide_test(guide_basic_12_Function_Structure)

guide_example(guide_basic_13_Void_Functions 20 "01-Foundations/00-Language-Basics/13-Void-Functions.cpp")
guide_test(guide_basic_13_Void_Functions)

guide_example(guide_basic_14_Return_Values 20 "01-Foundations/00-Language-Basics/14-Return-Values.cpp")
guide_test(guide_basic_14_Return_Values)

guide_example(guide_basic_15_Parameters 20 "01-Foundations/00-Language-Basics/15-Parameters.cpp")
guide_test(guide_basic_15_Parameters)

guide_example(guide_basic_16_Overloads 20 "01-Foundations/00-Language-Basics/16-Overloads.cpp")
guide_test(guide_basic_16_Overloads)

guide_example(guide_basic_17_Scope 20 "01-Foundations/00-Language-Basics/17-Scope.cpp")
guide_test(guide_basic_17_Scope)

guide_example(guide_basic_18_Value_Reference_Pointer 20 "01-Foundations/00-Language-Basics/18-Value-Reference-Pointer.cpp")
guide_test(guide_basic_18_Value_Reference_Pointer)

guide_example(guide_basic_19_Const_Parameters 20 "01-Foundations/00-Language-Basics/19-Const-Parameters.cpp")
guide_test(guide_basic_19_Const_Parameters)

guide_example(guide_basic_20_Recursion 20 "01-Foundations/00-Language-Basics/20-Recursion.cpp")
guide_test(guide_basic_20_Recursion)

guide_example(guide_basic_21_Function_Templates 20 "01-Foundations/00-Language-Basics/21-Function-Templates.cpp")
guide_test(guide_basic_21_Function_Templates)

guide_example(guide_basic_22_Inline_and_Lambdas 20 "01-Foundations/00-Language-Basics/22-Inline-and-Lambdas.cpp")
guide_test(guide_basic_22_Inline_and_Lambdas)

guide_foundation(1_01_01 20 "01-Foundations/Examples/1_01_01-std-cout.cpp")
guide_test(guide_1_01_01)

guide_foundation(1_01_02 20 "01-Foundations/Examples/1_01_02-std-cerr.cpp")
guide_test(guide_1_01_02)

guide_foundation(1_01_03 20 "01-Foundations/Examples/1_01_03-std-printf.cpp")
guide_test(guide_1_01_03)

guide_foundation(1_01_04 23 "01-Foundations/Examples/1_01_04-std-print.cpp")
guide_test(guide_1_01_04)

guide_foundation(1_01_05 23 "01-Foundations/Examples/1_01_05-std-println.cpp")
guide_test(guide_1_01_05)

guide_foundation(1_01_06 20 "01-Foundations/Examples/1_01_06-std-cin.cpp")
guide_fixture(guide_1_01_06 stdin.txt [==[ q
]==])
guide_test(guide_1_01_06 INPUT stdin.txt)

guide_foundation(1_01_07 20 "01-Foundations/Examples/1_01_07-std-getline.cpp")
guide_fixture(guide_1_01_07 stdin.txt [==[one record with spaces
]==])
guide_test(guide_1_01_07 INPUT stdin.txt)

guide_foundation(1_01_08 20 "01-Foundations/Examples/1_01_08-std-scanf.cpp")
guide_fixture(guide_1_01_08 stdin.txt [==[READY
]==])
guide_test(guide_1_01_08 INPUT stdin.txt)

guide_foundation(1_01_09 20 "01-Foundations/Examples/1_01_09-std-fgets.cpp")
guide_fixture(guide_1_01_09 stdin.txt [==[ping
]==])
guide_test(guide_1_01_09 INPUT stdin.txt)

guide_foundation(1_01_10 20 "01-Foundations/Examples/1_01_10-std-ifstream.cpp")
guide_fixture(guide_1_01_10 input.txt [==[jobs=4
]==])
guide_test(guide_1_01_10 ARGS "input.txt")

guide_foundation(1_01_11 20 "01-Foundations/Examples/1_01_11-std-ofstream.cpp")
guide_test(guide_1_01_11 ARGS "output.txt")

guide_foundation(1_01_12 20 "01-Foundations/Examples/1_01_12-std-fstream.cpp")
guide_test(guide_1_01_12 ARGS "rw.bin")

guide_foundation(1_01_13 20 "01-Foundations/Examples/1_01_13-std-FILE.cpp")
guide_test(guide_1_01_13 ARGS "scratch.txt")

guide_foundation(1_01_14 20 "01-Foundations/Examples/1_01_14-std-fopen.cpp")
guide_fixture(guide_1_01_14 magic.bin [==[Q]==])
guide_test(guide_1_01_14 ARGS "magic.bin")

guide_foundation(1_01_15 20 "01-Foundations/Examples/1_01_15-std-fread.cpp")
guide_fixture(guide_1_01_15 header.bin [==[LOG1]==])
guide_test(guide_1_01_15 ARGS "header.bin")

guide_foundation(1_01_16 20 "01-Foundations/Examples/1_01_16-std-fwrite.cpp")
guide_test(guide_1_01_16 ARGS "record.bin")

guide_foundation(1_01_17 20 "01-Foundations/Examples/1_01_17-std-fseek.cpp")
guide_fixture(guide_1_01_17 record.bin [==[AB]==])
guide_test(guide_1_01_17 ARGS "record.bin")

guide_foundation(1_01_18 20 "01-Foundations/Examples/1_01_18-std-ftell.cpp")
guide_fixture(guide_1_01_18 record.bin [==[AB]==])
guide_test(guide_1_01_18 ARGS "record.bin")

guide_foundation(1_01_19 20 "01-Foundations/Examples/1_01_19-std-fclose.cpp")
guide_test(guide_1_01_19 ARGS "commit.txt")

guide_foundation(1_01_20 20 "01-Foundations/Examples/1_01_20-std-ferror.cpp")
guide_fixture(guide_1_01_20 payload.bin [==[abc]==])
guide_test(guide_1_01_20 ARGS "payload.bin")

guide_foundation(1_01_21 20 "01-Foundations/Examples/1_01_21-std-fflush.cpp")
guide_test(guide_1_01_21)

guide_foundation(1_01_22 20 "01-Foundations/Examples/1_01_22-std-format.cpp")
guide_test(guide_1_01_22)

guide_foundation(1_01_23 20 "01-Foundations/Examples/1_01_23-std-snprintf.cpp")
guide_test(guide_1_01_23)

guide_foundation(1_01_24 20 "01-Foundations/Examples/1_01_24-std-to-chars.cpp")
guide_test(guide_1_01_24)

guide_foundation(1_01_25 20 "01-Foundations/Examples/1_01_25-std-from-chars.cpp")
guide_test(guide_1_01_25)

guide_foundation(1_02_01 20 "01-Foundations/Examples/1_02_01-std-unique-ptr.cpp")
guide_test(guide_1_02_01 ARGS "scratch.txt")

guide_foundation(1_02_02 20 "01-Foundations/Examples/1_02_02-std-shared-ptr.cpp")
guide_test(guide_1_02_02)

guide_foundation(1_02_03 20 "01-Foundations/Examples/1_02_03-std-weak-ptr.cpp")
guide_test(guide_1_02_03)

guide_foundation(1_02_04 20 "01-Foundations/Examples/1_02_04-std-make-unique.cpp")
guide_test(guide_1_02_04)

guide_foundation(1_02_05 20 "01-Foundations/Examples/1_02_05-std-make-shared.cpp")
guide_test(guide_1_02_05)

guide_foundation(1_02_06 20 "01-Foundations/Examples/1_02_06-std-malloc.cpp")
guide_test(guide_1_02_06)

guide_foundation(1_02_07 20 "01-Foundations/Examples/1_02_07-std-calloc.cpp")
guide_test(guide_1_02_07)

guide_foundation(1_02_08 20 "01-Foundations/Examples/1_02_08-std-realloc.cpp")
guide_test(guide_1_02_08)

guide_foundation(1_02_09 20 "01-Foundations/Examples/1_02_09-std-free.cpp")
guide_test(guide_1_02_09)

guide_foundation(1_02_10 20 "01-Foundations/Examples/1_02_10-new.cpp")
guide_test(guide_1_02_10)

guide_foundation(1_02_11 20 "01-Foundations/Examples/1_02_11-delete.cpp")
guide_test(guide_1_02_11)

guide_foundation(1_02_12 20 "01-Foundations/Examples/1_02_12-std-construct-at.cpp")
guide_test(guide_1_02_12)

guide_foundation(1_02_13 20 "01-Foundations/Examples/1_02_13-std-destroy-at.cpp")
guide_test(guide_1_02_13)

guide_foundation(1_02_14 20 "01-Foundations/Examples/1_02_14-std-align.cpp")
guide_test(guide_1_02_14)

guide_foundation(1_02_15 20 "01-Foundations/Examples/1_02_15-std-memcpy.cpp")
guide_test(guide_1_02_15)

guide_foundation(1_02_16 20 "01-Foundations/Examples/1_02_16-std-memmove.cpp")
guide_test(guide_1_02_16)

guide_foundation(1_02_17 20 "01-Foundations/Examples/1_02_17-std-memset.cpp")
guide_test(guide_1_02_17)

guide_foundation(1_02_18 20 "01-Foundations/Examples/1_02_18-std-bit-cast.cpp")
guide_test(guide_1_02_18)

guide_foundation(1_02_19 20 "01-Foundations/Examples/1_02_19-std-allocator.cpp")
guide_test(guide_1_02_19)

guide_foundation(1_02_20 20 "01-Foundations/Examples/1_02_20-std-pmr-memory-resource.cpp")
guide_test(guide_1_02_20)

guide_foundation(1_02_21 20 "01-Foundations/Examples/1_02_21-std-pmr-polymorphic-allocator.cpp")
guide_test(guide_1_02_21)

guide_foundation(1_02_22 20 "01-Foundations/Examples/1_02_22-std-pmr-monotonic-buffer-resource.cpp")
guide_test(guide_1_02_22)

guide_foundation(1_03_01 20 "01-Foundations/Examples/1_03_01-std-array.cpp")
guide_test(guide_1_03_01)

guide_foundation(1_03_02 20 "01-Foundations/Examples/1_03_02-std-vector.cpp")
guide_test(guide_1_03_02)

guide_foundation(1_03_03 20 "01-Foundations/Examples/1_03_03-std-deque.cpp")
guide_test(guide_1_03_03)

guide_foundation(1_03_04 20 "01-Foundations/Examples/1_03_04-std-list.cpp")
guide_test(guide_1_03_04)

guide_foundation(1_03_05 20 "01-Foundations/Examples/1_03_05-std-map.cpp")
guide_test(guide_1_03_05)

guide_foundation(1_03_06 20 "01-Foundations/Examples/1_03_06-std-set.cpp")
guide_test(guide_1_03_06)

guide_foundation(1_03_07 20 "01-Foundations/Examples/1_03_07-std-unordered-map.cpp")
guide_test(guide_1_03_07)

guide_foundation(1_03_08 20 "01-Foundations/Examples/1_03_08-std-unordered-set.cpp")
guide_test(guide_1_03_08)

guide_foundation(1_03_09 20 "01-Foundations/Examples/1_03_09-std-stack.cpp")
guide_test(guide_1_03_09)

guide_foundation(1_03_10 20 "01-Foundations/Examples/1_03_10-std-queue.cpp")
guide_test(guide_1_03_10)

guide_foundation(1_03_11 20 "01-Foundations/Examples/1_03_11-std-priority-queue.cpp")
guide_test(guide_1_03_11)

guide_foundation(1_03_12 20 "01-Foundations/Examples/1_03_12-std-string.cpp")
guide_test(guide_1_03_12)

guide_foundation(1_03_13 20 "01-Foundations/Examples/1_03_13-std-string-view.cpp")
guide_test(guide_1_03_13)

guide_foundation(1_03_14 20 "01-Foundations/Examples/1_03_14-std-span.cpp")
guide_test(guide_1_03_14)

guide_foundation(1_03_15 20 "01-Foundations/Examples/1_03_15-std-pair.cpp")
guide_test(guide_1_03_15)

guide_foundation(1_03_16 20 "01-Foundations/Examples/1_03_16-std-tuple.cpp")
guide_test(guide_1_03_16)

guide_foundation(1_03_17 20 "01-Foundations/Examples/1_03_17-std-get.cpp")
guide_test(guide_1_03_17)

guide_foundation(1_03_18 20 "01-Foundations/Examples/1_03_18-std-optional.cpp")
guide_test(guide_1_03_18)

guide_foundation(1_03_19 20 "01-Foundations/Examples/1_03_19-std-variant.cpp")
guide_test(guide_1_03_19)

guide_foundation(1_03_20 20 "01-Foundations/Examples/1_03_20-std-visit.cpp")
guide_test(guide_1_03_20)

guide_foundation(1_03_21 23 "01-Foundations/Examples/1_03_21-std-expected.cpp")
guide_test(guide_1_03_21)

guide_foundation(1_04_01 20 "01-Foundations/Examples/1_04_01-std-begin.cpp")
guide_test(guide_1_04_01)

guide_foundation(1_04_02 20 "01-Foundations/Examples/1_04_02-std-end.cpp")
guide_test(guide_1_04_02)

guide_foundation(1_04_03 20 "01-Foundations/Examples/1_04_03-std-distance.cpp")
guide_test(guide_1_04_03)

guide_foundation(1_04_04 20 "01-Foundations/Examples/1_04_04-std-advance.cpp")
guide_test(guide_1_04_04)

guide_foundation(1_04_05 20 "01-Foundations/Examples/1_04_05-std-back-inserter.cpp")
guide_test(guide_1_04_05)

guide_foundation(1_04_06 20 "01-Foundations/Examples/1_04_06-std-sort.cpp")
guide_test(guide_1_04_06)

guide_foundation(1_04_07 20 "01-Foundations/Examples/1_04_07-std-ranges-sort.cpp")
guide_test(guide_1_04_07)

guide_foundation(1_04_08 20 "01-Foundations/Examples/1_04_08-std-ranges-find-if.cpp")
guide_test(guide_1_04_08)

guide_foundation(1_04_09 20 "01-Foundations/Examples/1_04_09-std-ranges-lower-bound.cpp")
guide_test(guide_1_04_09)

guide_foundation(1_04_10 20 "01-Foundations/Examples/1_04_10-std-ranges-transform.cpp")
guide_test(guide_1_04_10)

guide_foundation(1_04_11 20 "01-Foundations/Examples/1_04_11-std-erase-if.cpp")
guide_test(guide_1_04_11)

guide_foundation(1_04_12 20 "01-Foundations/Examples/1_04_12-std-accumulate.cpp")
guide_test(guide_1_04_12)

guide_foundation(1_04_13 20 "01-Foundations/Examples/1_04_13-std-reduce.cpp")
guide_test(guide_1_04_13)

guide_foundation(1_04_14 20 "01-Foundations/Examples/1_04_14-std-transform-reduce.cpp")
guide_test(guide_1_04_14)

guide_foundation(1_04_15 20 "01-Foundations/Examples/1_04_15-std-exclusive-scan.cpp")
guide_test(guide_1_04_15)

guide_foundation(1_04_16 20 "01-Foundations/Examples/1_04_16-std-views-iota.cpp")
guide_test(guide_1_04_16)

guide_foundation(1_04_17 20 "01-Foundations/Examples/1_04_17-std-views-filter.cpp")
guide_test(guide_1_04_17)

guide_foundation(1_04_18 20 "01-Foundations/Examples/1_04_18-std-views-transform.cpp")
guide_test(guide_1_04_18)

guide_foundation(1_04_19 20 "01-Foundations/Examples/1_04_19-std-views-take.cpp")
guide_test(guide_1_04_19)

guide_foundation(1_05_01 20 "01-Foundations/Examples/1_05_01-Function-templates.cpp")
guide_test(guide_1_05_01)

guide_foundation(1_05_02 20 "01-Foundations/Examples/1_05_02-Class-templates.cpp")
guide_test(guide_1_05_02)

guide_foundation(1_05_03 20 "01-Foundations/Examples/1_05_03-Variadic-templates-and-fold-expressions.cpp")
guide_test(guide_1_05_03)

guide_foundation(1_05_04 20 "01-Foundations/Examples/1_05_04-Template-specialization-and-deduction.cpp")
guide_test(guide_1_05_04)

guide_foundation(1_05_05 20 "01-Foundations/Examples/1_05_05-requires.cpp")
guide_test(guide_1_05_05)

guide_foundation(1_05_06 20 "01-Foundations/Examples/1_05_06-std-same-as.cpp")
guide_test(guide_1_05_06)

guide_foundation(1_05_07 20 "01-Foundations/Examples/1_05_07-std-integral.cpp")
guide_test(guide_1_05_07)

guide_foundation(1_05_08 20 "01-Foundations/Examples/1_05_08-std-remove-cvref-t.cpp")
guide_test(guide_1_05_08)

guide_foundation(1_05_09 20 "01-Foundations/Examples/1_05_09-std-is-trivially-copyable-v.cpp")
guide_test(guide_1_05_09)

guide_foundation(1_05_10 20 "01-Foundations/Examples/1_05_10-std-move.cpp")
guide_test(guide_1_05_10)

guide_foundation(1_05_11 20 "01-Foundations/Examples/1_05_11-std-forward.cpp")
guide_test(guide_1_05_11)

guide_foundation(1_05_12 20 "01-Foundations/Examples/1_05_12-std-invoke.cpp")
guide_test(guide_1_05_12)

guide_foundation(1_05_13 20 "01-Foundations/Examples/1_05_13-std-function.cpp")
guide_test(guide_1_05_13)

guide_foundation(1_05_14 23 "01-Foundations/Examples/1_05_14-std-move-only-function.cpp")
guide_test(guide_1_05_14)

guide_foundation(1_05_15 20 "01-Foundations/Examples/1_05_15-constexpr.cpp")
guide_test(guide_1_05_15)

guide_foundation(1_05_16 20 "01-Foundations/Examples/1_05_16-consteval.cpp")
guide_test(guide_1_05_16)

guide_foundation(1_05_17 20 "01-Foundations/Examples/1_05_17-constinit.cpp")
guide_test(guide_1_05_17)

guide_foundation(1_05_18 20 "01-Foundations/Examples/1_05_18-if-constexpr.cpp")
guide_test(guide_1_05_18)

guide_foundation(1_05_19 20 "01-Foundations/Examples/1_05_19-static-assert.cpp")
guide_test(guide_1_05_19)

guide_foundation(1_06_01 20 "01-Foundations/Examples/1_06_01-std-thread.cpp")
guide_test(guide_1_06_01)

guide_foundation(1_06_02 20 "01-Foundations/Examples/1_06_02-std-jthread.cpp")
guide_test(guide_1_06_02)

guide_foundation(1_06_03 20 "01-Foundations/Examples/1_06_03-std-stop-source.cpp")
guide_test(guide_1_06_03)

guide_foundation(1_06_04 20 "01-Foundations/Examples/1_06_04-std-stop-token.cpp")
guide_test(guide_1_06_04)

guide_foundation(1_06_05 20 "01-Foundations/Examples/1_06_05-std-stop-callback.cpp")
guide_test(guide_1_06_05)

guide_foundation(1_06_06 20 "01-Foundations/Examples/1_06_06-std-mutex.cpp")
guide_test(guide_1_06_06)

guide_foundation(1_06_07 20 "01-Foundations/Examples/1_06_07-std-lock-guard.cpp")
guide_test(guide_1_06_07)

guide_foundation(1_06_08 20 "01-Foundations/Examples/1_06_08-std-unique-lock.cpp")
guide_test(guide_1_06_08)

guide_foundation(1_06_09 20 "01-Foundations/Examples/1_06_09-std-scoped-lock.cpp")
guide_test(guide_1_06_09)

guide_foundation(1_06_10 20 "01-Foundations/Examples/1_06_10-std-shared-mutex.cpp")
guide_test(guide_1_06_10)

guide_foundation(1_06_11 20 "01-Foundations/Examples/1_06_11-std-shared-lock.cpp")
guide_test(guide_1_06_11)

guide_foundation(1_06_12 20 "01-Foundations/Examples/1_06_12-std-condition-variable.cpp")
guide_test(guide_1_06_12)

guide_foundation(1_06_13 20 "01-Foundations/Examples/1_06_13-std-condition-variable-any.cpp")
guide_test(guide_1_06_13)

guide_foundation(1_06_14 20 "01-Foundations/Examples/1_06_14-std-counting-semaphore.cpp")
guide_test(guide_1_06_14)

guide_foundation(1_06_15 20 "01-Foundations/Examples/1_06_15-std-latch.cpp")
guide_test(guide_1_06_15)

guide_foundation(1_06_16 20 "01-Foundations/Examples/1_06_16-std-barrier.cpp")
guide_test(guide_1_06_16)

guide_foundation(1_06_17 20 "01-Foundations/Examples/1_06_17-std-atomic.cpp")
guide_test(guide_1_06_17)

guide_foundation(1_06_18 20 "01-Foundations/Examples/1_06_18-std-atomic-ref.cpp")
guide_test(guide_1_06_18)

guide_foundation(1_06_19 20 "01-Foundations/Examples/1_06_19-std-memory-order.cpp")
guide_test(guide_1_06_19)

guide_foundation(1_06_20 20 "01-Foundations/Examples/1_06_20-std-async.cpp")
guide_test(guide_1_06_20)

guide_foundation(1_06_21 20 "01-Foundations/Examples/1_06_21-std-future.cpp")
guide_test(guide_1_06_21)

guide_foundation(1_06_22 20 "01-Foundations/Examples/1_06_22-std-promise.cpp")
guide_test(guide_1_06_22)

guide_foundation(1_06_23 20 "01-Foundations/Examples/1_06_23-std-packaged-task.cpp")
guide_test(guide_1_06_23)

guide_foundation(1_06_24 20 "01-Foundations/Examples/1_06_24-std-chrono-steady-clock.cpp")
guide_test(guide_1_06_24)

guide_foundation(1_06_25 20 "01-Foundations/Examples/1_06_25-std-chrono-system-clock.cpp")
guide_test(guide_1_06_25)

guide_foundation(1_06_26 20 "01-Foundations/Examples/1_06_26-std-chrono-duration.cpp")
guide_test(guide_1_06_26)

guide_foundation(1_07_01 20 "01-Foundations/Examples/1_07_01-std-size-t.cpp")
guide_test(guide_1_07_01)

guide_foundation(1_07_02 20 "01-Foundations/Examples/1_07_02-std-uint32-t.cpp")
guide_test(guide_1_07_02)

guide_foundation(1_07_03 20 "01-Foundations/Examples/1_07_03-std-numeric-limits.cpp")
guide_test(guide_1_07_03)

guide_foundation(1_07_04 20 "01-Foundations/Examples/1_07_04-std-endian.cpp")
guide_test(guide_1_07_04)

guide_foundation(1_07_05 23 "01-Foundations/Examples/1_07_05-std-byteswap.cpp")
guide_test(guide_1_07_05)

guide_foundation(1_07_06 20 "01-Foundations/Examples/1_07_06-std-errc.cpp")
guide_test(guide_1_07_06)

guide_foundation(1_07_07 20 "01-Foundations/Examples/1_07_07-std-error-code.cpp")
guide_test(guide_1_07_07)

guide_foundation(1_07_08 20 "01-Foundations/Examples/1_07_08-std-system-error.cpp")
guide_test(guide_1_07_08)

guide_foundation(1_07_09 20 "01-Foundations/Examples/1_07_09-assert.cpp")
guide_test(guide_1_07_09)

guide_foundation(1_07_10 20 "01-Foundations/Examples/1_07_10-std-source-location.cpp")
guide_test(guide_1_07_10)

guide_foundation(1_07_11 20 "01-Foundations/Examples/1_07_11-noexcept.cpp")
guide_test(guide_1_07_11)

guide_foundation(1_07_12 20 "01-Foundations/Examples/1_07_12-extern-C/counter.c" "01-Foundations/Examples/1_07_12-extern-C/main.cpp")
guide_test(guide_1_07_12)

guide_foundation(1_07_13 20 "01-Foundations/Examples/1_07_13-Static-assert.c")
guide_test(guide_1_07_13)

guide_foundation(1_07_14 20 "01-Foundations/Examples/1_07_14-Alignas.c")
guide_test(guide_1_07_14)

guide_foundation(1_07_15 20 "01-Foundations/Examples/1_07_15-Atomic.c")
guide_test(guide_1_07_15)

guide_foundation(1_07_16 20 "01-Foundations/Examples/1_07_16-atomic-load-explicit.c")
guide_test(guide_1_07_16)

guide_foundation(1_07_17 20 "01-Foundations/Examples/1_07_17-atomic-store-explicit.c")
guide_test(guide_1_07_17)

guide_example(guide_stdlib_fs 20 "Examples/stdlib_fs/main.cpp")
target_include_directories(guide_stdlib_fs PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_stdlib_fs ARGS fresh-directory)

guide_example(guide_shortcut_model 20 "Examples/shortcut_model/main.cpp")
target_include_directories(guide_shortcut_model PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_shortcut_model ARGS new-shortcut-fixture)

guide_example(guide_desktop_ports 20 "Examples/desktop_ports/main.cpp")
target_include_directories(guide_desktop_ports PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_desktop_ports)

guide_example(guide_tensor_infer 20 "Examples/tensor_infer/main.cpp")
target_include_directories(guide_tensor_infer PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_tensor_infer)

guide_example(guide_cpu_tensor 20 "Examples/cpu_tensor/main.cpp")
target_include_directories(guide_cpu_tensor PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_cpu_tensor)

guide_example(guide_autodiff 20 "Examples/autodiff/main.cpp")
target_include_directories(guide_autodiff PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_autodiff ARGS linear-checkpoint.txt)

guide_example(guide_dense_models 20 "Examples/dense_models/main.cpp")
target_include_directories(guide_dense_models PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_dense_models)

guide_example(guide_vision 20 "Examples/vision/main.cpp")
target_include_directories(guide_vision PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_vision)

guide_example(guide_language 20 "Examples/language/main.cpp")
target_include_directories(guide_language PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_language)

guide_example(guide_transformer 20 "Examples/transformer/main.cpp")
target_include_directories(guide_transformer PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_transformer ARGS transformer-checkpoint.txt)

guide_example(guide_gpu_core 20 "Examples/gpu_core/main.cpp")
target_include_directories(guide_gpu_core PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_gpu_core)

guide_example(guide_crt_pipes 20 "Examples/crt_pipes/main.cpp")
target_include_directories(guide_crt_pipes PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/cpu_tensor"
    "${CMAKE_CURRENT_SOURCE_DIR}/Examples/autodiff")
guide_test(guide_crt_pipes)

guide_example(guide_sse_parser 20 "Examples/http_inference/test_sse.cpp")
guide_test(guide_sse_parser)
guide_example(guide_onnx_fixture 20 "Examples/onnx_inference/make_fixture.cpp")
guide_test(guide_onnx_fixture ARGS identity.onnx)

add_library(guide_plugin SHARED "Examples/plugins/plugin.c")
target_compile_definitions(guide_plugin PRIVATE CCREF_PLUGIN_BUILD)
guide_example(guide_plugin_host 20 "Examples/plugins/host.cpp")
target_link_libraries(guide_plugin_host PRIVATE ${CMAKE_DL_LIBS})
guide_test(guide_plugin_host ARGS $<TARGET_FILE:guide_plugin>)

if(UNIX)
    guide_example(guide_posix_files 20 "Examples/posix_files/main.cpp")
    guide_test(guide_posix_files ARGS .)
    guide_example(guide_posix_process 20 "Examples/posix_process/main.cpp")
    guide_test(guide_posix_process)
    guide_example(guide_posix_spawn_pipes 20 "Examples/posix_spawn_pipes/main.cpp")
    guide_test(guide_posix_spawn_pipes)
    guide_example(guide_posix_ipc 20 "Examples/posix_ipc/main.cpp")
    guide_test(guide_posix_ipc ARGS ipc-pipes pipe-only)
    option(GUIDE_TEST_LOCAL_IPC "Run socket and POSIX shared-memory smoke tests" OFF)
    if(GUIDE_TEST_LOCAL_IPC AND BUILD_TESTING)
        file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/fixtures/ipc-full")
        add_test(NAME guide_posix_ipc_full
            COMMAND "${CMAKE_COMMAND}"
                "-DEXAMPLE=$<TARGET_FILE:guide_posix_ipc>"
                "-DCASE_DIRECTORY=${CMAKE_CURRENT_BINARY_DIR}/fixtures/ipc-full"
                -DARGUMENTS=full
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunExample.cmake")
        set_tests_properties(guide_posix_ipc_full PROPERTIES TIMEOUT 20)
    endif()
    find_program(GUIDE_BASH_EXECUTABLE bash)
    if(GUIDE_BASH_EXECUTABLE AND BUILD_TESTING)
        add_test(NAME guide_bash_shortcuts
            COMMAND "${GUIDE_BASH_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/Examples/posix_rc/check.sh"
                "${CMAKE_CURRENT_BINARY_DIR}/fixtures/bash-shortcuts")
        set_tests_properties(guide_bash_shortcuts PROPERTIES TIMEOUT 20)
    endif()
endif()

if(MINGW)
    target_link_options(guide_plugin_host PRIVATE -municode)
endif()

if(WIN32)
    guide_example(guide_win_files 20 "Examples/win_files/main.cpp")
    guide_test(guide_win_files ARGS native-file-fixture)
    guide_example(guide_win_proc 20 "Examples/win_proc/main.cpp")
    guide_test(guide_win_proc)
    guide_example(guide_win_ipc 20 "Examples/win_ipc/main.cpp")
    guide_test(guide_win_ipc)
    guide_example(guide_win_launch 20 "Examples/win_launch/main.cpp")
    guide_test(guide_win_launch)
    guide_example(guide_cmd_install 20 "Examples/cmd_install/main.cpp")
    target_link_libraries(guide_cmd_install PRIVATE advapi32)
    guide_test(guide_cmd_install ARGS preview "C:/Dev/Shortcuts/macros.txt")
    if(MINGW)
        foreach(target guide_win_files guide_win_launch guide_cmd_install)
            target_link_options(${target} PRIVATE -municode)
        endforeach()
    endif()
endif()

option(GUIDE_BUILD_SDL3 "Build SDL3 windows and SDL GPU examples" OFF)
option(GUIDE_BUILD_IMGUI "Build the SDL3 and Dear ImGui overlay" OFF)
option(GUIDE_BUILD_QT6 "Build the Qt6 tray example" OFF)
option(GUIDE_BUILD_HTTP "Build the libcurl and JSON inference client" OFF)
option(GUIDE_BUILD_LLAMA "Build native GGUF inference with the pinned llama.cpp checkout" OFF)
option(GUIDE_BUILD_ONNX "Build ONNX Runtime session and provider examples" OFF)
option(GUIDE_BUILD_VULKAN "Build the Vulkan 1.3 matrix example" OFF)
option(GUIDE_BUILD_CUDA "Build CUDA and cuBLAS matrix examples" OFF)
option(GUIDE_BUILD_METAL "Build native macOS Metal and menu-bar examples" OFF)
option(GUIDE_BUILD_NATIVE_DESKTOP "Build the Win32 or X11 desktop example" OFF)
option(GUIDE_BUILD_PORTAL "Build the Linux GlobalShortcuts portal example" OFF)

if(GUIDE_BUILD_SDL3)
    add_subdirectory(Examples/sdl_window)
    add_subdirectory(Examples/SDL_gpu)
endif()

if(GUIDE_BUILD_IMGUI)
    add_subdirectory(Examples/imgui_overlay)
endif()

if(GUIDE_BUILD_QT6)
    add_subdirectory(Examples/qt_tray)
endif()

if(GUIDE_BUILD_HTTP)
    add_subdirectory(Examples/http_inference)
endif()

if(GUIDE_BUILD_LLAMA)
    add_subdirectory(Examples/llama_native)
endif()

if(GUIDE_BUILD_ONNX)
    add_subdirectory(Examples/onnx_inference)
endif()

if(GUIDE_BUILD_VULKAN)
    add_subdirectory(Examples/vulkan_gemm)
endif()

if(GUIDE_BUILD_PORTAL)
    add_subdirectory(Examples/portal_hotkey)
endif()

if(GUIDE_BUILD_CUDA)
    enable_language(CUDA)
    find_package(CUDAToolkit REQUIRED)
    add_executable(guide_cuda_gemm Examples/cuda_gemm/main.cu)
    set_target_properties(guide_cuda_gemm PROPERTIES CUDA_STANDARD 20 CUDA_STANDARD_REQUIRED ON)
    target_link_libraries(guide_cuda_gemm PRIVATE CUDA::cudart CUDA::cublas)
endif()

if(GUIDE_BUILD_METAL)
    if(NOT APPLE)
        message(FATAL_ERROR "The Metal and AppKit examples require macOS")
    endif()
    enable_language(OBJCXX)
    add_executable(guide_metal_gemm Examples/metal_gemm/main.mm)
    add_executable(guide_mac_tray Examples/mac_tray/main.mm)
    foreach(target guide_metal_gemm guide_mac_tray)
        target_compile_options(${target} PRIVATE -fobjc-arc)
        set_target_properties(${target} PROPERTIES
            OBJCXX_STANDARD 20 OBJCXX_STANDARD_REQUIRED ON)
    endforeach()
    target_link_libraries(guide_metal_gemm PRIVATE
        "-framework Foundation" "-framework Metal" "-framework MetalPerformanceShaders")
    target_link_libraries(guide_mac_tray PRIVATE "-framework AppKit" "-framework Carbon")
endif()

if(GUIDE_BUILD_NATIVE_DESKTOP)
    if(WIN32)
        guide_example(guide_win_tray 20 Examples/win_tray/main.cpp)
        target_link_libraries(guide_win_tray PRIVATE user32 shell32)
    elseif(UNIX AND NOT APPLE)
        find_package(X11 REQUIRED)
        guide_example(guide_x11_hotkey 20 Examples/x11_hotkey/main.cpp)
        target_link_libraries(guide_x11_hotkey PRIVATE X11::X11)
    endif()
endif()
