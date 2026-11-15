//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Master source index
//! ============================================================================
/// Follow the same IDs as the Word and PDF guide.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! How to read the source edition
/// Open a chapter to read declarations, memory/OS behavior, parameters and error contracts. Open
/// its example to compile and run the complete program.
/// Each foundation listing is its own executable. Native C11, CUDA and Objective-C++ use .c, .cu
/// and .mm companions with their required toolchains.
/// Run cmake -S . -B build, cmake --build build, and ctest --test-dir build.
///
//# Platform and API comparison tables  Guide/00-Comparison-Tables.cpp\n\n//! Adapted language basics from UnSorted/1-BP
//# Program structure and console output  Guide/01-Foundations/00-Language-Basics/01-Hello-World.cpp
/// Original  UnSorted/1-BP/1-Basic/basic.cPP
//# Variables const and type deduction  Guide/01-Foundations/00-Language-Basics/02-Variables.cpp
/// Original  UnSorted/1-BP/2-Basic/1-Variables.cPP
//# Numeric character text and Boolean types  Guide/01-Foundations/00-Language-Basics/03-Data-Types.cpp
/// Original  UnSorted/1-BP/2-Basic/2-data_types.cpp
//# Arithmetic and mathematical functions  Guide/01-Foundations/00-Language-Basics/04-Arithmetic.cpp
/// Original  UnSorted/1-BP/2-Basic/3-operators.c++
//# Comparisons and ordering  Guide/01-Foundations/00-Language-Basics/05-Comparisons.cpp
/// Original  UnSorted/1-BP/2-Basic/4-combining_operators.Cc
//# Formatted input and line input  Guide/01-Foundations/00-Language-Basics/06-Console-Input.cpp
/// Original  UnSorted/1-BP/3-loop_conditions/1-Simple_IO.cc
//# If else switch and the conditional operator  Guide/01-Foundations/00-Language-Basics/07-Conditions.cpp
/// Original  UnSorted/1-BP/3-loop_conditions/2-if_Conditional.CpP
//# Boolean logic and short circuiting  Guide/01-Foundations/00-Language-Basics/08-Logical-Operators.cpp
/// Original  UnSorted/1-BP/3-loop_conditions/3-Logical_operators.cPp
//# While do while and explicit termination  Guide/01-Foundations/00-Language-Basics/09-While-Loops.cpp
/// Original  UnSorted/1-BP/3-loop_conditions/4-While_loops.CpP
//# For loops break and continue  Guide/01-Foundations/00-Language-Basics/10-For-Loops.cpp
/// Original  UnSorted/1-BP/3-loop_conditions/5-For_loops.CPp
//# Addresses pointers and dynamic ownership  Guide/01-Foundations/00-Language-Basics/11-Pointers.cpp
/// Original  UnSorted/1-BP/3-loop_conditions/6-pointers.Cpp
//# Declarations definitions and calls  Guide/01-Foundations/00-Language-Basics/12-Function-Structure.cpp
/// Original  UnSorted/1-BP/4-Functions/1-Functions.cpp
//# Functions returning void  Guide/01-Foundations/00-Language-Basics/13-Void-Functions.cpp
/// Original  UnSorted/1-BP/4-Functions/2-Functions_void.cpp
//# Returning values  Guide/01-Foundations/00-Language-Basics/14-Return-Values.cpp
/// Original  UnSorted/1-BP/4-Functions/3-Functions_retrun.CpP
//# Passing named arguments to a function  Guide/01-Foundations/00-Language-Basics/15-Parameters.cpp
/// Original  UnSorted/1-BP/4-Functions/4-Functions_Parameters.Cpp
//# Function overloads  Guide/01-Foundations/00-Language-Basics/16-Overloads.cpp
/// Original  UnSorted/1-BP/4-Functions/5-Functions_overloaded.cpp
//# Global local and nested scope  Guide/01-Foundations/00-Language-Basics/17-Scope.cpp
/// Original  UnSorted/1-BP/4-Functions/6-Scope.CpP
//# Value reference and pointer parameters  Guide/01-Foundations/00-Language-Basics/18-Value-Reference-Pointer.cpp
/// Original  UnSorted/1-BP/4-Functions/7-passing.cpp
//# Const value and reference parameters  Guide/01-Foundations/00-Language-Basics/19-Const-Parameters.cpp
/// Original  UnSorted/1-BP/4-Functions/8-const_parameter.cpp
//# Recursive calls and base cases  Guide/01-Foundations/00-Language-Basics/20-Recursion.cpp
/// Original  UnSorted/1-BP/4-Functions/9-recursion.cpp
//# Generic functions and mixed argument types  Guide/01-Foundations/00-Language-Basics/21-Function-Templates.cpp
/// Original  UnSorted/1-BP/4-Functions/10-templates.cpp
//# Inline definitions and lambda expressions  Guide/01-Foundations/00-Language-Basics/22-Inline-and-Lambdas.cpp
/// Original  UnSorted/1-BP/4-Functions/11-line.cpp

//! 1. Basic C/C++ Functionality
/// |
//! ----- [1.01] I/O Streams & Formatting
//# Guide/01-Foundations/01-IO-Streams-and-Formatting.cpp
/// |     -------- [1.01.01] std::cout
//# Guide/01-Foundations/Examples/1_01_01-std-cout.cpp
/// |     -------- [1.01.02] std::cerr
//# Guide/01-Foundations/Examples/1_01_02-std-cerr.cpp
/// |     -------- [1.01.03] std::printf
//# Guide/01-Foundations/Examples/1_01_03-std-printf.cpp
/// |     -------- [1.01.04] std::print
//# Guide/01-Foundations/Examples/1_01_04-std-print.cpp
/// |     -------- [1.01.05] std::println
//# Guide/01-Foundations/Examples/1_01_05-std-println.cpp
/// |     -------- [1.01.06] std::cin
//# Guide/01-Foundations/Examples/1_01_06-std-cin.cpp
/// |     -------- [1.01.07] std::getline
//# Guide/01-Foundations/Examples/1_01_07-std-getline.cpp
/// |     -------- [1.01.08] std::scanf
//# Guide/01-Foundations/Examples/1_01_08-std-scanf.cpp
/// |     -------- [1.01.09] std::fgets
//# Guide/01-Foundations/Examples/1_01_09-std-fgets.cpp
/// |     -------- [1.01.10] std::ifstream
//# Guide/01-Foundations/Examples/1_01_10-std-ifstream.cpp
/// |     -------- [1.01.11] std::ofstream
//# Guide/01-Foundations/Examples/1_01_11-std-ofstream.cpp
/// |     -------- [1.01.12] std::fstream
//# Guide/01-Foundations/Examples/1_01_12-std-fstream.cpp
/// |     -------- [1.01.13] std::FILE
//# Guide/01-Foundations/Examples/1_01_13-std-FILE.cpp
/// |     -------- [1.01.14] std::fopen
//# Guide/01-Foundations/Examples/1_01_14-std-fopen.cpp
/// |     -------- [1.01.15] std::fread
//# Guide/01-Foundations/Examples/1_01_15-std-fread.cpp
/// |     -------- [1.01.16] std::fwrite
//# Guide/01-Foundations/Examples/1_01_16-std-fwrite.cpp
/// |     -------- [1.01.17] std::fseek
//# Guide/01-Foundations/Examples/1_01_17-std-fseek.cpp
/// |     -------- [1.01.18] std::ftell
//# Guide/01-Foundations/Examples/1_01_18-std-ftell.cpp
/// |     -------- [1.01.19] std::fclose
//# Guide/01-Foundations/Examples/1_01_19-std-fclose.cpp
/// |     -------- [1.01.20] std::ferror
//# Guide/01-Foundations/Examples/1_01_20-std-ferror.cpp
/// |     -------- [1.01.21] std::fflush
//# Guide/01-Foundations/Examples/1_01_21-std-fflush.cpp
/// |     -------- [1.01.22] std::format
//# Guide/01-Foundations/Examples/1_01_22-std-format.cpp
/// |     -------- [1.01.23] std::snprintf
//# Guide/01-Foundations/Examples/1_01_23-std-snprintf.cpp
/// |     -------- [1.01.24] std::to_chars
//# Guide/01-Foundations/Examples/1_01_24-std-to-chars.cpp
/// |     -------- [1.01.25] std::from_chars
//# Guide/01-Foundations/Examples/1_01_25-std-from-chars.cpp
/// |
//! ----- [1.02] Memory & Pointers
//# Guide/01-Foundations/02-Memory-and-Pointers.cpp
/// |     -------- [1.02.01] std::unique_ptr
//# Guide/01-Foundations/Examples/1_02_01-std-unique-ptr.cpp
/// |     -------- [1.02.02] std::shared_ptr
//# Guide/01-Foundations/Examples/1_02_02-std-shared-ptr.cpp
/// |     -------- [1.02.03] std::weak_ptr
//# Guide/01-Foundations/Examples/1_02_03-std-weak-ptr.cpp
/// |     -------- [1.02.04] std::make_unique
//# Guide/01-Foundations/Examples/1_02_04-std-make-unique.cpp
/// |     -------- [1.02.05] std::make_shared
//# Guide/01-Foundations/Examples/1_02_05-std-make-shared.cpp
/// |     -------- [1.02.06] std::malloc
//# Guide/01-Foundations/Examples/1_02_06-std-malloc.cpp
/// |     -------- [1.02.07] std::calloc
//# Guide/01-Foundations/Examples/1_02_07-std-calloc.cpp
/// |     -------- [1.02.08] std::realloc
//# Guide/01-Foundations/Examples/1_02_08-std-realloc.cpp
/// |     -------- [1.02.09] std::free
//# Guide/01-Foundations/Examples/1_02_09-std-free.cpp
/// |     -------- [1.02.10] new
//# Guide/01-Foundations/Examples/1_02_10-new.cpp
/// |     -------- [1.02.11] delete
//# Guide/01-Foundations/Examples/1_02_11-delete.cpp
/// |     -------- [1.02.12] std::construct_at
//# Guide/01-Foundations/Examples/1_02_12-std-construct-at.cpp
/// |     -------- [1.02.13] std::destroy_at
//# Guide/01-Foundations/Examples/1_02_13-std-destroy-at.cpp
/// |     -------- [1.02.14] std::align
//# Guide/01-Foundations/Examples/1_02_14-std-align.cpp
/// |     -------- [1.02.15] std::memcpy
//# Guide/01-Foundations/Examples/1_02_15-std-memcpy.cpp
/// |     -------- [1.02.16] std::memmove
//# Guide/01-Foundations/Examples/1_02_16-std-memmove.cpp
/// |     -------- [1.02.17] std::memset
//# Guide/01-Foundations/Examples/1_02_17-std-memset.cpp
/// |     -------- [1.02.18] std::bit_cast
//# Guide/01-Foundations/Examples/1_02_18-std-bit-cast.cpp
/// |     -------- [1.02.19] std::allocator
//# Guide/01-Foundations/Examples/1_02_19-std-allocator.cpp
/// |     -------- [1.02.20] std::pmr::memory_resource
//# Guide/01-Foundations/Examples/1_02_20-std-pmr-memory-resource.cpp
/// |     -------- [1.02.21] std::pmr::polymorphic_allocator
//# Guide/01-Foundations/Examples/1_02_21-std-pmr-polymorphic-allocator.cpp
/// |     -------- [1.02.22] std::pmr::monotonic_buffer_resource
//# Guide/01-Foundations/Examples/1_02_22-std-pmr-monotonic-buffer-resource.cpp
/// |
//! ----- [1.03] STL Containers & Views
//# Guide/01-Foundations/03-Containers-and-Views.cpp
/// |     -------- [1.03.01] std::array
//# Guide/01-Foundations/Examples/1_03_01-std-array.cpp
/// |     -------- [1.03.02] std::vector
//# Guide/01-Foundations/Examples/1_03_02-std-vector.cpp
/// |     -------- [1.03.03] std::deque
//# Guide/01-Foundations/Examples/1_03_03-std-deque.cpp
/// |     -------- [1.03.04] std::list
//# Guide/01-Foundations/Examples/1_03_04-std-list.cpp
/// |     -------- [1.03.05] std::map
//# Guide/01-Foundations/Examples/1_03_05-std-map.cpp
/// |     -------- [1.03.06] std::set
//# Guide/01-Foundations/Examples/1_03_06-std-set.cpp
/// |     -------- [1.03.07] std::unordered_map
//# Guide/01-Foundations/Examples/1_03_07-std-unordered-map.cpp
/// |     -------- [1.03.08] std::unordered_set
//# Guide/01-Foundations/Examples/1_03_08-std-unordered-set.cpp
/// |     -------- [1.03.09] std::stack
//# Guide/01-Foundations/Examples/1_03_09-std-stack.cpp
/// |     -------- [1.03.10] std::queue
//# Guide/01-Foundations/Examples/1_03_10-std-queue.cpp
/// |     -------- [1.03.11] std::priority_queue
//# Guide/01-Foundations/Examples/1_03_11-std-priority-queue.cpp
/// |     -------- [1.03.12] std::string
//# Guide/01-Foundations/Examples/1_03_12-std-string.cpp
/// |     -------- [1.03.13] std::string_view
//# Guide/01-Foundations/Examples/1_03_13-std-string-view.cpp
/// |     -------- [1.03.14] std::span
//# Guide/01-Foundations/Examples/1_03_14-std-span.cpp
/// |     -------- [1.03.15] std::pair
//# Guide/01-Foundations/Examples/1_03_15-std-pair.cpp
/// |     -------- [1.03.16] std::tuple
//# Guide/01-Foundations/Examples/1_03_16-std-tuple.cpp
/// |     -------- [1.03.17] std::get
//# Guide/01-Foundations/Examples/1_03_17-std-get.cpp
/// |     -------- [1.03.18] std::optional
//# Guide/01-Foundations/Examples/1_03_18-std-optional.cpp
/// |     -------- [1.03.19] std::variant
//# Guide/01-Foundations/Examples/1_03_19-std-variant.cpp
/// |     -------- [1.03.20] std::visit
//# Guide/01-Foundations/Examples/1_03_20-std-visit.cpp
/// |     -------- [1.03.21] std::expected
//# Guide/01-Foundations/Examples/1_03_21-std-expected.cpp
/// |
//! ----- [1.04] Iterators Algorithms & Numeric Reductions
//# Guide/01-Foundations/04-Iterators-and-Algorithms.cpp
/// |     -------- [1.04.01] std::begin
//# Guide/01-Foundations/Examples/1_04_01-std-begin.cpp
/// |     -------- [1.04.02] std::end
//# Guide/01-Foundations/Examples/1_04_02-std-end.cpp
/// |     -------- [1.04.03] std::distance
//# Guide/01-Foundations/Examples/1_04_03-std-distance.cpp
/// |     -------- [1.04.04] std::advance
//# Guide/01-Foundations/Examples/1_04_04-std-advance.cpp
/// |     -------- [1.04.05] std::back_inserter
//# Guide/01-Foundations/Examples/1_04_05-std-back-inserter.cpp
/// |     -------- [1.04.06] std::sort
//# Guide/01-Foundations/Examples/1_04_06-std-sort.cpp
/// |     -------- [1.04.07] std::ranges::sort
//# Guide/01-Foundations/Examples/1_04_07-std-ranges-sort.cpp
/// |     -------- [1.04.08] std::ranges::find_if
//# Guide/01-Foundations/Examples/1_04_08-std-ranges-find-if.cpp
/// |     -------- [1.04.09] std::ranges::lower_bound
//# Guide/01-Foundations/Examples/1_04_09-std-ranges-lower-bound.cpp
/// |     -------- [1.04.10] std::ranges::transform
//# Guide/01-Foundations/Examples/1_04_10-std-ranges-transform.cpp
/// |     -------- [1.04.11] std::erase_if
//# Guide/01-Foundations/Examples/1_04_11-std-erase-if.cpp
/// |     -------- [1.04.12] std::accumulate
//# Guide/01-Foundations/Examples/1_04_12-std-accumulate.cpp
/// |     -------- [1.04.13] std::reduce
//# Guide/01-Foundations/Examples/1_04_13-std-reduce.cpp
/// |     -------- [1.04.14] std::transform_reduce
//# Guide/01-Foundations/Examples/1_04_14-std-transform-reduce.cpp
/// |     -------- [1.04.15] std::exclusive_scan
//# Guide/01-Foundations/Examples/1_04_15-std-exclusive-scan.cpp
/// |     -------- [1.04.16] std::views::iota
//# Guide/01-Foundations/Examples/1_04_16-std-views-iota.cpp
/// |     -------- [1.04.17] std::views::filter
//# Guide/01-Foundations/Examples/1_04_17-std-views-filter.cpp
/// |     -------- [1.04.18] std::views::transform
//# Guide/01-Foundations/Examples/1_04_18-std-views-transform.cpp
/// |     -------- [1.04.19] std::views::take
//# Guide/01-Foundations/Examples/1_04_19-std-views-take.cpp
/// |
//! ----- [1.05] Templates & Generic Programming
//# Guide/01-Foundations/05-Templates-and-Generic-Programming.cpp
/// |     -------- [1.05.01] Function templates
//# Guide/01-Foundations/Examples/1_05_01-Function-templates.cpp
/// |     -------- [1.05.02] Class templates
//# Guide/01-Foundations/Examples/1_05_02-Class-templates.cpp
/// |     -------- [1.05.03] Variadic templates and fold expressions
//# Guide/01-Foundations/Examples/1_05_03-Variadic-templates-and-fold-expressions.cpp
/// |     -------- [1.05.04] Template specialization and deduction
//# Guide/01-Foundations/Examples/1_05_04-Template-specialization-and-deduction.cpp
/// |     -------- [1.05.05] requires
//# Guide/01-Foundations/Examples/1_05_05-requires.cpp
/// |     -------- [1.05.06] std::same_as
//# Guide/01-Foundations/Examples/1_05_06-std-same-as.cpp
/// |     -------- [1.05.07] std::integral
//# Guide/01-Foundations/Examples/1_05_07-std-integral.cpp
/// |     -------- [1.05.08] std::remove_cvref_t
//# Guide/01-Foundations/Examples/1_05_08-std-remove-cvref-t.cpp
/// |     -------- [1.05.09] std::is_trivially_copyable_v
//# Guide/01-Foundations/Examples/1_05_09-std-is-trivially-copyable-v.cpp
/// |     -------- [1.05.10] std::move
//# Guide/01-Foundations/Examples/1_05_10-std-move.cpp
/// |     -------- [1.05.11] std::forward
//# Guide/01-Foundations/Examples/1_05_11-std-forward.cpp
/// |     -------- [1.05.12] std::invoke
//# Guide/01-Foundations/Examples/1_05_12-std-invoke.cpp
/// |     -------- [1.05.13] std::function
//# Guide/01-Foundations/Examples/1_05_13-std-function.cpp
/// |     -------- [1.05.14] std::move_only_function
//# Guide/01-Foundations/Examples/1_05_14-std-move-only-function.cpp
/// |     -------- [1.05.15] constexpr
//# Guide/01-Foundations/Examples/1_05_15-constexpr.cpp
/// |     -------- [1.05.16] consteval
//# Guide/01-Foundations/Examples/1_05_16-consteval.cpp
/// |     -------- [1.05.17] constinit
//# Guide/01-Foundations/Examples/1_05_17-constinit.cpp
/// |     -------- [1.05.18] if constexpr
//# Guide/01-Foundations/Examples/1_05_18-if-constexpr.cpp
/// |     -------- [1.05.19] static_assert
//# Guide/01-Foundations/Examples/1_05_19-static-assert.cpp
/// |
//! ----- [1.06] Concurrency & Time
//# Guide/01-Foundations/06-Concurrency-and-Time.cpp
/// |     -------- [1.06.01] std::thread
//# Guide/01-Foundations/Examples/1_06_01-std-thread.cpp
/// |     -------- [1.06.02] std::jthread
//# Guide/01-Foundations/Examples/1_06_02-std-jthread.cpp
/// |     -------- [1.06.03] std::stop_source
//# Guide/01-Foundations/Examples/1_06_03-std-stop-source.cpp
/// |     -------- [1.06.04] std::stop_token
//# Guide/01-Foundations/Examples/1_06_04-std-stop-token.cpp
/// |     -------- [1.06.05] std::stop_callback
//# Guide/01-Foundations/Examples/1_06_05-std-stop-callback.cpp
/// |     -------- [1.06.06] std::mutex
//# Guide/01-Foundations/Examples/1_06_06-std-mutex.cpp
/// |     -------- [1.06.07] std::lock_guard
//# Guide/01-Foundations/Examples/1_06_07-std-lock-guard.cpp
/// |     -------- [1.06.08] std::unique_lock
//# Guide/01-Foundations/Examples/1_06_08-std-unique-lock.cpp
/// |     -------- [1.06.09] std::scoped_lock
//# Guide/01-Foundations/Examples/1_06_09-std-scoped-lock.cpp
/// |     -------- [1.06.10] std::shared_mutex
//# Guide/01-Foundations/Examples/1_06_10-std-shared-mutex.cpp
/// |     -------- [1.06.11] std::shared_lock
//# Guide/01-Foundations/Examples/1_06_11-std-shared-lock.cpp
/// |     -------- [1.06.12] std::condition_variable
//# Guide/01-Foundations/Examples/1_06_12-std-condition-variable.cpp
/// |     -------- [1.06.13] std::condition_variable_any
//# Guide/01-Foundations/Examples/1_06_13-std-condition-variable-any.cpp
/// |     -------- [1.06.14] std::counting_semaphore
//# Guide/01-Foundations/Examples/1_06_14-std-counting-semaphore.cpp
/// |     -------- [1.06.15] std::latch
//# Guide/01-Foundations/Examples/1_06_15-std-latch.cpp
/// |     -------- [1.06.16] std::barrier
//# Guide/01-Foundations/Examples/1_06_16-std-barrier.cpp
/// |     -------- [1.06.17] std::atomic
//# Guide/01-Foundations/Examples/1_06_17-std-atomic.cpp
/// |     -------- [1.06.18] std::atomic_ref
//# Guide/01-Foundations/Examples/1_06_18-std-atomic-ref.cpp
/// |     -------- [1.06.19] std::memory_order
//# Guide/01-Foundations/Examples/1_06_19-std-memory-order.cpp
/// |     -------- [1.06.20] std::async
//# Guide/01-Foundations/Examples/1_06_20-std-async.cpp
/// |     -------- [1.06.21] std::future
//# Guide/01-Foundations/Examples/1_06_21-std-future.cpp
/// |     -------- [1.06.22] std::promise
//# Guide/01-Foundations/Examples/1_06_22-std-promise.cpp
/// |     -------- [1.06.23] std::packaged_task
//# Guide/01-Foundations/Examples/1_06_23-std-packaged-task.cpp
/// |     -------- [1.06.24] std::chrono::steady_clock
//# Guide/01-Foundations/Examples/1_06_24-std-chrono-steady-clock.cpp
/// |     -------- [1.06.25] std::chrono::system_clock
//# Guide/01-Foundations/Examples/1_06_25-std-chrono-system-clock.cpp
/// |     -------- [1.06.26] std::chrono::duration
//# Guide/01-Foundations/Examples/1_06_26-std-chrono-duration.cpp
/// |
//! ----- [1.07] Types Error Contracts & C11 Interoperability
//# Guide/01-Foundations/07-Types-Errors-and-C11.cpp
/// |     -------- [1.07.01] std::size_t
//# Guide/01-Foundations/Examples/1_07_01-std-size-t.cpp
/// |     -------- [1.07.02] std::uint32_t
//# Guide/01-Foundations/Examples/1_07_02-std-uint32-t.cpp
/// |     -------- [1.07.03] std::numeric_limits
//# Guide/01-Foundations/Examples/1_07_03-std-numeric-limits.cpp
/// |     -------- [1.07.04] std::endian
//# Guide/01-Foundations/Examples/1_07_04-std-endian.cpp
/// |     -------- [1.07.05] std::byteswap
//# Guide/01-Foundations/Examples/1_07_05-std-byteswap.cpp
/// |     -------- [1.07.06] std::errc
//# Guide/01-Foundations/Examples/1_07_06-std-errc.cpp
/// |     -------- [1.07.07] std::error_code
//# Guide/01-Foundations/Examples/1_07_07-std-error-code.cpp
/// |     -------- [1.07.08] std::system_error
//# Guide/01-Foundations/Examples/1_07_08-std-system-error.cpp
/// |     -------- [1.07.09] assert
//# Guide/01-Foundations/Examples/1_07_09-assert.cpp
/// |     -------- [1.07.10] std::source_location
//# Guide/01-Foundations/Examples/1_07_10-std-source-location.cpp
/// |     -------- [1.07.11] noexcept
//# Guide/01-Foundations/Examples/1_07_11-noexcept.cpp
/// |     -------- [1.07.12] extern "C"
//# Guide/01-Foundations/Examples/1_07_12-extern-C/counter.h
/// |     -------- [1.07.13] _Static_assert
//# Guide/01-Foundations/Examples/1_07_13-Static-assert.c
/// |     -------- [1.07.14] _Alignas
//# Guide/01-Foundations/Examples/1_07_14-Alignas.c
/// |     -------- [1.07.15] _Atomic
//# Guide/01-Foundations/Examples/1_07_15-Atomic.c
/// |     -------- [1.07.16] atomic_load_explicit
//# Guide/01-Foundations/Examples/1_07_16-atomic-load-explicit.c
/// |     -------- [1.07.17] atomic_store_explicit
//# Guide/01-Foundations/Examples/1_07_17-atomic-store-explicit.c

//! 2. System Programming and OS Internals
/// |
//! ----- [2.01] Filesystem and Durable Storage
//# Guide/02-System-Programming/01-Filesystem-and-Durable-Storage.cpp
/// |     -------- [2.01.01] std::filesystem::path
//# Guide/Examples/stdlib_fs/main.cpp
/// |     -------- [2.01.02] std::filesystem::status
//# Guide/Examples/stdlib_fs/main.cpp
/// |     -------- [2.01.03] std::filesystem::file_size
//# Guide/Examples/stdlib_fs/main.cpp
/// |     -------- [2.01.04] std::filesystem::directory_iterator
//# Guide/Examples/stdlib_fs/main.cpp
/// |     -------- [2.01.05] std::filesystem::recursive_directory_iterator
//# Guide/Examples/stdlib_fs/main.cpp
/// |     -------- [2.01.06] std::filesystem::create_directories
//# Guide/Examples/stdlib_fs/main.cpp
/// |     -------- [2.01.07] std::filesystem::remove
//# Guide/Examples/stdlib_fs/main.cpp
/// |     -------- [2.01.08] std::filesystem::rename
//# Guide/Examples/stdlib_fs/main.cpp
/// |     -------- [2.01.09] fsync
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.10] FlushFileBuffers
//# Guide/Examples/win_files/main.cpp
/// |     -------- [2.01.11] ReplaceFileW
//# Guide/Examples/win_files/main.cpp
/// |     -------- [2.01.12] open
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.13] openat
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.14] read
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.15] write
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.16] close
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.17] pread
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.18] pwrite
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.19] lseek
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.20] fstat
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.21] CreateFileW
//# Guide/Examples/win_files/main.cpp
/// |     -------- [2.01.22] ReadFile
//# Guide/Examples/win_files/main.cpp
/// |     -------- [2.01.23] WriteFile
//# Guide/Examples/win_files/main.cpp
/// |     -------- [2.01.24] CloseHandle
//# Guide/Examples/win_files/main.cpp
/// |     -------- [2.01.25] GetLastError
//# Guide/Examples/win_files/main.cpp
/// |     -------- [2.01.26] SymlinkRaceGuard
//# Guide/Examples/posix_files/main.cpp
/// |     -------- [2.01.27] DurableFileWriter
//# Guide/Examples/posix_files/main.cpp
/// |
//! ----- [2.02] Processes, Threads and Cancellation
//# Guide/02-System-Programming/02-Processes-Threads-and-Cancellation.cpp
/// |     -------- [2.02.01] CreateProcessW
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [2.02.02] posix_spawn
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.03] posix_spawnp
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.04] fork
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.05] execve
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.06] WaitForSingleObject
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [2.02.07] GetExitCodeProcess
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [2.02.08] waitpid
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.09] kill
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.10] _beginthreadex
//# Guide/Examples/win_proc/main.cpp
/// |     -------- [2.02.11] pthread_create
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.12] pthread_join
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.13] GetEnvironmentVariableW
//# Guide/Examples/win_proc/main.cpp
/// |     -------- [2.02.14] SetEnvironmentVariableW
//# Guide/Examples/win_proc/main.cpp
/// |     -------- [2.02.15] getenv
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.16] setenv
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.17] sigaction
//# Guide/Examples/posix_process/main.cpp
/// |     -------- [2.02.18] CreateJobObjectW
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [2.02.19] AssignProcessToJobObject
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [2.02.20] ProcessGroupPolicy
//# Guide/Examples/posix_process/main.cpp
/// |
//! ----- [2.03] IPC and Event Multiplexing
//# Guide/02-System-Programming/03-IPC-and-Event-Multiplexing.cpp
/// |     -------- [2.03.01] CreatePipe
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [2.03.02] SetHandleInformation
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [2.03.03] pipe
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.04] dup2
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.05] fcntl
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.06] CreateNamedPipeW
//# Guide/Examples/win_ipc/main.cpp
/// |     -------- [2.03.07] ConnectNamedPipe
//# Guide/Examples/win_ipc/main.cpp
/// |     -------- [2.03.08] mkfifo
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.09] socket
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.10] bind
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.11] listen
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.12] accept
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.13] connect
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.14] send
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.15] recv
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.16] CreateFileMappingW
//# Guide/Examples/win_ipc/main.cpp
/// |     -------- [2.03.17] MapViewOfFile
//# Guide/Examples/win_ipc/main.cpp
/// |     -------- [2.03.18] UnmapViewOfFile
//# Guide/Examples/win_ipc/main.cpp
/// |     -------- [2.03.19] shm_open
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.20] mmap
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.21] munmap
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.22] poll
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.23] FramedMessageChannel
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.24] epoll_create1
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.25] epoll_ctl
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.26] epoll_wait
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.27] kqueue
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.28] kevent
//# Guide/Examples/posix_ipc/main.cpp
/// |     -------- [2.03.29] CreateIoCompletionPort
//# Guide/Examples/win_ipc/main.cpp
/// |     -------- [2.03.30] GetQueuedCompletionStatus
//# Guide/Examples/win_ipc/main.cpp
/// |     -------- [2.03.31] CancelIoEx
//# Guide/Examples/win_ipc/main.cpp
/// |
//! ----- [2.04] Dynamic Libraries, Packaging and ABI
//# Guide/02-System-Programming/04-Dynamic-Libraries-Packaging-and-ABI.cpp
/// |     -------- [2.04.01] LoadLibraryExW
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.02] GetProcAddress
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.03] FreeLibrary
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.04] dlopen
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.05] dlsym
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.06] dlerror
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.07] dlclose
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.08] PluginApiV1
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.09] OpaqueHandleABI
//# Guide/Examples/plugins/plugin_api.h
/// |     -------- [2.04.10] LibrarySearchPolicy
//# Guide/Examples/plugins/plugin_api.h

//! 3. CMD PowerShell and Cross Platform Shortcut Engine
/// |
//! ----- [3.01] Subprocess Launch and Capture
//# Guide/03-Shell-and-Shortcuts/01-Subprocess-Launch-and-Capture.cpp
/// |     -------- [3.01.01] _popen
//# Guide/Examples/crt_pipes/main.cpp
/// |     -------- [3.01.02] _wpopen
//# Guide/Examples/crt_pipes/main.cpp
/// |     -------- [3.01.03] _pclose
//# Guide/Examples/crt_pipes/main.cpp
/// |     -------- [3.01.04] popen
//# Guide/Examples/crt_pipes/main.cpp
/// |     -------- [3.01.05] pclose
//# Guide/Examples/crt_pipes/main.cpp
/// |     -------- [3.01.06] CreateProcessW
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.07] STARTUPINFOEXW
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.08] PROC_THREAD_ATTRIBUTE_HANDLE_LIST
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.09] InitializeProcThreadAttributeList
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.10] UpdateProcThreadAttribute
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.11] DeleteProcThreadAttributeList
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.12] posix_spawn_file_actions_init
//# Guide/Examples/posix_spawn_pipes/main.cpp
/// |     -------- [3.01.13] posix_spawn_file_actions_adddup2
//# Guide/Examples/posix_spawn_pipes/main.cpp
/// |     -------- [3.01.14] posix_spawn_file_actions_addclose
//# Guide/Examples/posix_spawn_pipes/main.cpp
/// |     -------- [3.01.15] posix_spawn_file_actions_destroy
//# Guide/Examples/posix_spawn_pipes/main.cpp
/// |     -------- [3.01.16] ProcessSpec
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.17] ProcessResult
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.18] AsyncProcessRunner
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.19] CancellationPolicy
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.20] WindowsArgvEncoder
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.21] CmdEscaper
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.22] PowerShellInvocation
//# Guide/Examples/win_launch/main.cpp
/// |     -------- [3.01.23] PosixArgvPolicy
//# Guide/Examples/posix_spawn_pipes/main.cpp
/// |
//! ----- [3.02] Shortcut Model and Install Lifecycle
//# Guide/03-Shell-and-Shortcuts/02-Shortcut-Model-and-Install-Lifecycle.cpp
/// |     -------- [3.02.01] ShortcutDefinition
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.02] ShortcutRegistry
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.03] ShortcutNameValidator
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.04] NavigateAction
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.05] RunProgramAction
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.06] ShellMacroAction
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.07] ShortcutInstaller
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.08] InstallReceipt
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.09] RollbackPlan
//# Guide/Examples/shortcut_model/main.cpp
/// |     -------- [3.02.10] StartupFileLock
//# Guide/Examples/shortcut_model/main.cpp
/// |
//! ----- [3.03] PowerShell Profiles and Function Dispatch
//# Guide/03-Shell-and-Shortcuts/03-PowerShell-Profiles-and-Function-Dispatch.cpp
/// |     -------- [3.03.01] $PROFILE
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.02] $PROFILE.CurrentUserAllHosts
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.03] $PROFILE.CurrentUserCurrentHost
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.04] function
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.05] Set-Location
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.06] Set-Alias
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.07] Join-Path
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.08] Get-ExecutionPolicy
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.09] Parser.ParseInput
//# Guide/Examples/powershell_profile/install.ps1
/// |     -------- [3.03.10] PowerShellProfileWriter
//# Guide/Examples/powershell_profile/install.ps1
/// |
//! ----- [3.04] CMD AutoRun and DOSKEY
//# Guide/03-Shell-and-Shortcuts/04-CMD-AutoRun-and-DOSKEY.cpp
/// |     -------- [3.04.01] cmd.exe /d
//# Guide/Examples/cmd_install/main.cpp
/// |     -------- [3.04.02] doskey /macrofile
//# Guide/Examples/cmd_install/main.cpp
/// |     -------- [3.04.03] cd /d
//# Guide/Examples/cmd_install/main.cpp
/// |     -------- [3.04.04] RegCreateKeyExW
//# Guide/Examples/cmd_install/main.cpp
/// |     -------- [3.04.05] RegGetValueW
//# Guide/Examples/cmd_install/main.cpp
/// |     -------- [3.04.06] RegCloseKey
//# Guide/Examples/cmd_install/main.cpp
/// |     -------- [3.04.07] RegSetValueExW
//# Guide/Examples/cmd_install/main.cpp
/// |     -------- [3.04.08] RegDeleteValueW
//# Guide/Examples/cmd_install/main.cpp
/// |     -------- [3.04.09] CmdAutoRunInstaller
//# Guide/Examples/cmd_install/main.cpp
/// |
//! ----- [3.05] Linux and macOS Shell Startup
//# Guide/03-Shell-and-Shortcuts/05-Linux-and-macOS-Shell-Startup.cpp
/// |     -------- [3.05.01] .bashrc
//# Guide/Examples/posix_rc/install.sh
/// |     -------- [3.05.02] .bash_profile
//# Guide/Examples/posix_rc/install.sh
/// |     -------- [3.05.03] .zshrc
//# Guide/Examples/posix_rc/install.sh
/// |     -------- [3.05.04] .zprofile
//# Guide/Examples/posix_rc/install.sh
/// |     -------- [3.05.05] ShellFunctionWriter
//# Guide/Examples/posix_rc/install.sh
/// |     -------- [3.05.06] PosixShortcutInstaller
//# Guide/Examples/posix_rc/install.sh
/// |     -------- [3.05.07] ShellIntegrationTests
//# Guide/Examples/posix_rc/install.sh

//! 4. GUI Development SDL3 and Native Desktop Integration
/// |
//! ----- [4.01] SDL3 Lifecycle and Event Loop
//# Guide/04-GUI-and-SDL3/01-SDL3-Lifecycle-and-Event-Loop.cpp
/// |     -------- [4.01.01] SDL_Init
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.02] SDL_Quit
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.03] SDL_GetError
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.04] SDL_CreateWindow
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.05] SDL_DestroyWindow
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.06] SDL_GetWindowSizeInPixels
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.07] SDL_PollEvent
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.08] SDL_WaitEventTimeout
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.09] SDL_Event
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.10] UiDispatcher
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.11] WindowRegistry
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.01.12] FrameScheduler
//# Guide/Examples/sdl_window/main.cpp
/// |
//! ----- [4.02] SDL3 Rendering and Resource Ownership
//# Guide/04-GUI-and-SDL3/02-SDL3-Rendering-and-Resource-Ownership.cpp
/// |     -------- [4.02.01] SDL_CreateWindowAndRenderer
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.02] SDL_CreateRenderer
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.03] SDL_DestroyRenderer
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.04] SDL_SetRenderDrawColor
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.05] SDL_RenderClear
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.06] SDL_RenderPresent
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.07] SDL_CreateTexture
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.08] SDL_UpdateTexture
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.09] SDL_RenderTexture
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.10] SDL_DestroyTexture
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.11] RenderBackend
//# Guide/Examples/sdl_window/main.cpp
/// |     -------- [4.02.12] DirtyWindowPolicy
//# Guide/Examples/sdl_window/main.cpp
/// |
//! ----- [4.03] Dear ImGui Immediate Mode
//# Guide/04-GUI-and-SDL3/03-Dear-ImGui-Immediate-Mode.cpp
/// |     -------- [4.03.01] ImGui::CreateContext
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.02] ImGui::NewFrame
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.03] ImGui::Render
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.04] ImGui::DestroyContext
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.05] ImGui_ImplSDL3_InitForSDLRenderer
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.06] ImGui_ImplSDL3_ProcessEvent
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.07] ImGui_ImplSDL3_NewFrame
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.08] ImGui_ImplSDLRenderer3_Init
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.09] ImGui_ImplSDLRenderer3_RenderDrawData
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.10] ImGui_ImplSDLRenderer3_NewFrame
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.11] ImGui_ImplSDLRenderer3_Shutdown
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.12] ImGui_ImplSDL3_Shutdown
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.13] ImGui::Begin
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.14] ImGui::End
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.15] ImGui::GetDrawData
//# Guide/Examples/imgui_overlay/main.cpp
/// |     -------- [4.03.16] OverlayController
//# Guide/Examples/imgui_overlay/main.cpp
/// |
//! ----- [4.04] Win32 Window Procedure, Tray and Hotkeys
//# Guide/04-GUI-and-SDL3/04-Win32-Window-Procedure-Tray-and-Hotkeys.cpp
/// |     -------- [4.04.01] RegisterClassExW
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.02] CreateWindowExW
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.03] WndProc
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.04] DefWindowProcW
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.05] GetMessageW
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.06] TranslateMessage
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.07] DispatchMessageW
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.08] PostQuitMessage
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.09] RegisterHotKey
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.10] UnregisterHotKey
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.11] WM_HOTKEY
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.12] NOTIFYICONDATAW
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.13] Shell_NotifyIconW
//# Guide/Examples/win_tray/main.cpp
/// |     -------- [4.04.14] RegisterWindowMessageW
//# Guide/Examples/win_tray/main.cpp
/// |
//! ----- [4.05] Qt6 and Native Desktop Differences
//# Guide/04-GUI-and-SDL3/05-Qt6-and-Native-Desktop-Differences.cpp
/// |     -------- [4.05.01] QApplication
//# Guide/Examples/qt_tray/main.cpp
/// |     -------- [4.05.02] QMainWindow
//# Guide/Examples/qt_tray/main.cpp
/// |     -------- [4.05.03] QWindow
//# Guide/Examples/qt_tray/main.cpp
/// |     -------- [4.05.04] QAction
//# Guide/Examples/qt_tray/main.cpp
/// |     -------- [4.05.05] QShortcut
//# Guide/Examples/qt_tray/main.cpp
/// |     -------- [4.05.06] QSystemTrayIcon
//# Guide/Examples/qt_tray/main.cpp
/// |     -------- [4.05.07] StatusNotifierItem
//# Guide/Examples/qt_tray/main.cpp
/// |     -------- [4.05.08] XGrabKey
//# Guide/Examples/x11_hotkey/main.cpp
/// |     -------- [4.05.09] XDG GlobalShortcuts portal
//# Guide/Examples/portal_hotkey/main.cpp
/// |     -------- [4.05.10] NSStatusBar
//# Guide/Examples/mac_tray/main.mm
/// |     -------- [4.05.11] NSStatusItem
//# Guide/Examples/mac_tray/main.mm
/// |     -------- [4.05.12] RegisterEventHotKey
//# Guide/Examples/mac_tray/main.mm
/// |     -------- [4.05.13] UnregisterEventHotKey
//# Guide/Examples/mac_tray/main.mm
/// |     -------- [4.05.14] TrayAdapter
//# Guide/Examples/desktop_ports/main.cpp
/// |     -------- [4.05.15] GlobalShortcutAdapter
//# Guide/Examples/desktop_ports/main.cpp
/// |     -------- [4.05.16] UiIntegrationTests
//# Guide/Examples/desktop_ports/main.cpp

//! 5. AI Inference and Native llama cpp Integration
/// |
//! ----- [5.01] Local HTTP and Streaming
//# Guide/05-AI-Inference/01-Local-HTTP-and-Streaming.cpp
/// |     -------- [5.01.01] curl_global_init
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.02] curl_global_cleanup
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.03] curl_easy_init
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.04] curl_easy_cleanup
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.05] curl_easy_setopt
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.06] curl_easy_perform
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.07] curl_easy_getinfo
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.08] curl_slist_append
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.09] curl_slist_free_all
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.10] curl_easy_strerror
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.11] CURLOPT_WRITEFUNCTION
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.12] CURLOPT_XFERINFOFUNCTION
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.13] SseDecoder
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.14] nlohmann::json
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.15] json::dump
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.16] json::parse
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.17] json::get
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.18] ChatCompletionRequest
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.19] StreamChunk
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.20] InferenceClient
//# Guide/Examples/http_inference/main.cpp
/// |     -------- [5.01.21] LoopbackEndpointPolicy
//# Guide/Examples/http_inference/main.cpp
/// |
//! ----- [5.02] llama cpp Native Model and Context
//# Guide/05-AI-Inference/02-llama-cpp-Native-Model-and-Context.cpp
/// |     -------- [5.02.01] llama_backend_init
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.02] llama_backend_free
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.03] llama_model_default_params
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.04] llama_model_load_from_file
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.05] llama_model_get_vocab
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.06] llama_model_free
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.07] llama_context_default_params
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.08] llama_init_from_model
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.09] llama_free
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.10] llama_chat_apply_template
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.11] llama_tokenize
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.12] llama_token_to_piece
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.13] llama_batch_get_one
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.14] llama_decode
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.15] llama_vocab_is_eog
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.16] llama_sampler_chain_default_params
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.17] llama_sampler_chain_init
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.18] llama_sampler_chain_add
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.19] llama_sampler_init_top_k
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.20] llama_sampler_init_temp
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.21] llama_sampler_init_dist
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.22] llama_sampler_sample
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.23] llama_sampler_free
//# Guide/Examples/llama_native/main.cpp
/// |     -------- [5.02.24] NativeGenerationLoop
//# Guide/Examples/llama_native/main.cpp
/// |
//! ----- [5.03] ONNX Runtime C and C++ Bindings
//# Guide/05-AI-Inference/03-ONNX-Runtime-C-and-C-Bindings.cpp
/// |     -------- [5.03.01] OrtGetApiBase
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.02] OrtApiBase::GetApi
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.03] OrtApi::GetErrorMessage
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.04] OrtApi::ReleaseStatus
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.05] Ort::Env
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.06] Ort::SessionOptions
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.07] Ort::Session
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.08] Ort::Session::Run
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.09] Ort::MemoryInfo::CreateCpu
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.10] Ort::Value::CreateTensor
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.11] Ort::Value::GetTensorData
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.12] Ort::IoBinding
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.13] Ort::IoBinding::BindInput
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.14] Ort::IoBinding::BindOutput
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.15] CPU EP
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.16] CUDA EP
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.17] DirectML EP
//# Guide/Examples/onnx_inference/main.cpp
/// |     -------- [5.03.18] CoreML EP
//# Guide/Examples/onnx_inference/main.cpp
/// |
//! ----- [5.04] Tensor Memory and Deployment
//# Guide/05-AI-Inference/04-Tensor-Memory-and-Deployment.cpp
/// |     -------- [5.04.01] TensorShape
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.02] TensorView
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.03] TensorBuffer
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.04] DType
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.05] TensorValidator
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.06] DeviceTensorLease
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.07] InferenceContractTests
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.08] GGUF Model Manifest
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.09] ONNX Model Manifest
//# Guide/Examples/tensor_infer/main.cpp
/// |     -------- [5.04.10] InferenceBackpressure
//# Guide/Examples/tensor_infer/main.cpp

//! 6. AI Models from Scratch
/// |
//! ----- [6.01] Tensor and Numeric Foundation
//# Guide/06-AI-from-Scratch/01-Tensor-and-Numeric-Foundation.cpp
/// |     -------- [6.01.01] Tensor
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.02] TensorStorage
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.03] TensorShape
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.04] strided_view
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.05] matmul
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.06] add_bias
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.07] reduce_sum
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.08] logsumexp
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.09] softmax
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.10] cross_entropy
//# Guide/Examples/cpu_tensor/main.cpp
/// |     -------- [6.01.11] binary_cross_entropy_with_logits
//# Guide/Examples/cpu_tensor/main.cpp
/// |
//! ----- [6.02] Training and Automatic Differentiation
//# Guide/06-AI-from-Scratch/02-Training-and-Automatic-Differentiation.cpp
/// |     -------- [6.02.01] Variable
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.02] Tape
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.03] backward
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.04] zero_grad
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.05] finite_difference_gradient
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.06] gradient_check
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.07] sgd_step
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.08] momentum_step
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.09] adamw_step
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.10] clip_grad_norm
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.11] BatchIterator
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.12] train_epoch
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.13] evaluate
//# Guide/Examples/autodiff/main.cpp
/// |     -------- [6.02.14] Checkpoint
//# Guide/Examples/autodiff/main.cpp
/// |
//! ----- [6.03] Linear Models and Deep Networks
//# Guide/06-AI-from-Scratch/03-Linear-Models-and-Deep-Networks.cpp
/// |     -------- [6.03.01] LinearRegression
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.02] LogisticRegression
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.03] Linear
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.04] ReLU
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.05] GELU
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.06] Dropout
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.07] MLP
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.08] mean_squared_error
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.09] classification_accuracy
//# Guide/Examples/dense_models/main.cpp
/// |     -------- [6.03.10] confusion_matrix
//# Guide/Examples/dense_models/main.cpp
/// |
//! ----- [6.04] Computer Vision
//# Guide/06-AI-from-Scratch/04-Computer-Vision.cpp
/// |     -------- [6.04.01] ImageBatch
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.02] normalize_image
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.03] random_crop
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.04] conv2d
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.05] conv2d_backward
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.06] max_pool2d
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.07] ConvNet
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.08] intersection_over_union
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.09] non_max_suppression
//# Guide/Examples/vision/main.cpp
/// |     -------- [6.04.10] mean_average_precision
//# Guide/Examples/vision/main.cpp
/// |
//! ----- [6.05] Language Models and Tokenizers
//# Guide/06-AI-from-Scratch/05-Language-Models-and-Tokenizers.cpp
/// |     -------- [6.05.01] CorpusSplit
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.02] NGramLM
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.03] perplexity
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.04] BpeTrainer
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.05] BpeTokenizer
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.06] encode
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.07] decode
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.08] CausalBatch
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.09] temperature_sample
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.10] top_k_sample
//# Guide/Examples/language/main.cpp
/// |     -------- [6.05.11] top_p_sample
//# Guide/Examples/language/main.cpp
/// |
//! ----- [6.06] Transformers and Small LLMs
//# Guide/06-AI-from-Scratch/06-Transformers-and-Small-LLMs.cpp
/// |     -------- [6.06.01] TokenEmbedding
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.02] RoPE
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.03] RMSNorm
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.04] scaled_dot_product_attention
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.05] causal_mask
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.06] KVCache
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.07] SwiGLU
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.08] TransformerBlock
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.09] DecoderOnlyLM
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.10] LrSchedule
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.11] generate
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.12] ModelCheckpoint
//# Guide/Examples/transformer/main.cpp
/// |     -------- [6.06.13] TinyLlmEvaluation
//# Guide/Examples/transformer/main.cpp

//! 7. GPU Computing for AI and GUI
/// |
//! ----- [7.01] GPU Execution and Memory
//# Guide/07-GPU-Computing/01-GPU-Execution-and-Memory.cpp
/// |     -------- [7.01.01] GpuDevice
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.02] GpuBuffer
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.03] CommandEncoder
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.04] GpuFence
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.05] matmul_reference
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.06] compare_tensors
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.07] GemmBenchmark
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.08] GemmShape
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.09] UploadRing
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.10] FramesInFlight
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.01.11] DeviceBudget
//# Guide/Examples/gpu_core/main.cpp
/// |
//! ----- [7.02] CUDA Runtime and cuBLAS on NVIDIA
//# Guide/07-GPU-Computing/02-CUDA-Runtime-and-cuBLAS-on-NVIDIA.cpp
/// |     -------- [7.02.01] cudaGetDeviceCount
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.02] cudaSetDevice
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.03] cudaMalloc
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.04] cudaFree
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.05] cudaMemcpyAsync
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.06] cudaStreamCreate
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.07] cudaStreamSynchronize
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.08] cudaStreamDestroy
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.09] cudaEventRecord
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.10] cudaEventElapsedTime
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.11] cudaGetLastError
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.12] cudaGetErrorString
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.13] gemm_tiled_kernel
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.14] cublasCreate
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.15] cublasSetStream
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.16] cublasSgemm
//# Guide/Examples/cuda_gemm/main.cu
/// |     -------- [7.02.17] cublasDestroy
//# Guide/Examples/cuda_gemm/main.cu
/// |
//! ----- [7.03] Vulkan Compute on Windows and Linux
//# Guide/07-GPU-Computing/03-Vulkan-Compute-on-Windows-and-Linux.cpp
/// |     -------- [7.03.01] vkCreateInstance
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.02] vkEnumeratePhysicalDevices
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.03] vkCreateDevice
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.04] vkCreateBuffer
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.05] vkGetBufferMemoryRequirements
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.06] vkAllocateMemory
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.07] vkBindBufferMemory
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.08] vkCreateShaderModule
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.09] vkCreateDescriptorSetLayout
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.10] vkCreateComputePipelines
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.11] vkCmdBindPipeline
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.12] vkCmdDispatch
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.13] vkCmdPipelineBarrier2
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.14] vkQueueSubmit2
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.15] vkAcquireNextImageKHR
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.16] vkQueuePresentKHR
//# Guide/Examples/vulkan_gemm/main.cpp
/// |     -------- [7.03.17] MoltenVK Portability Profile
//# Guide/Examples/vulkan_gemm/main.cpp
/// |
//! ----- [7.04] Metal Compute on macOS
//# Guide/07-GPU-Computing/04-Metal-Compute-on-macOS.cpp
/// |     -------- [7.04.01] MTLCreateSystemDefaultDevice
//# Guide/Examples/metal_gemm/main.mm
/// |     -------- [7.04.02] MTLDevice
//# Guide/Examples/metal_gemm/main.mm
/// |     -------- [7.04.03] MTLCommandQueue
//# Guide/Examples/metal_gemm/main.mm
/// |     -------- [7.04.04] MTLBuffer
//# Guide/Examples/metal_gemm/main.mm
/// |     -------- [7.04.05] MTLComputePipelineState
//# Guide/Examples/metal_gemm/main.mm
/// |     -------- [7.04.06] MTLComputeCommandEncoder
//# Guide/Examples/metal_gemm/main.mm
/// |     -------- [7.04.07] MTLCommandBuffer
//# Guide/Examples/metal_gemm/main.mm
/// |     -------- [7.04.08] MTLSharedEvent
//# Guide/Examples/metal_gemm/main.mm
/// |     -------- [7.04.09] MPSMatrixMultiplication
//# Guide/Examples/metal_gemm/main.mm
/// |
//! ----- [7.05] SDL GPU and Render Interop
//# Guide/07-GPU-Computing/05-SDL-GPU-and-Render-Interop.cpp
/// |     -------- [7.05.01] SDL_CreateGPUDevice
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.02] SDL_ClaimWindowForGPUDevice
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.03] SDL_DestroyGPUDevice
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.04] SDL_CreateGPUBuffer
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.05] SDL_CreateGPUComputePipeline
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.06] SDL_CreateGPUGraphicsPipeline
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.07] SDL_AcquireGPUCommandBuffer
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.08] SDL_BeginGPUComputePass
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.09] SDL_DispatchGPUCompute
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.10] SDL_EndGPUComputePass
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.11] SDL_SubmitGPUCommandBuffer
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.12] SDL_WaitAndAcquireGPUSwapchainTexture
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.13] SDL_BeginGPURenderPass
//# Guide/Examples/SDL_gpu/main.cpp
/// |     -------- [7.05.14] SDL_EndGPURenderPass
//# Guide/Examples/SDL_gpu/main.cpp
/// |
//! ----- [7.06] Integrated AI and GUI Architecture
//# Guide/07-GPU-Computing/06-Integrated-AI-and-GUI-Architecture.cpp
/// |     -------- [7.06.01] GpuTensorInterop
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.06.02] FrameGraph
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.06.03] PresentationFence
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.06.04] BackendCapabilities
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.06.05] BackendSelector
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.06.06] CpuFallbackPolicy
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.06.07] GpuProfiler
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.06.08] DeviceLossRecovery
//# Guide/Examples/gpu_core/main.cpp
/// |     -------- [7.06.09] CrossBackendValidation
//# Guide/Examples/gpu_core/main.cpp
