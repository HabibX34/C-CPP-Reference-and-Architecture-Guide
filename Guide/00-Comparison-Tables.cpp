//! C AND C++ REFERENCE GUIDE
//! Platform and API comparisons
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Open Guide/00-Index.cpp for per-API contracts and complete examples.

//! Comparison 1
/// Platform               | C++20 compile and link         | Run
/// Windows · Developer    | cl /nologo /std:c++20 /EHsc    | example.exe
/// Command Prompt         | /W4 main.cpp /Fe:example.exe   |
/// Linux · GCC            | g++ -std=c++20 -Wall -Wextra   | ./example
///                        | -Wpedantic -pthread main.cpp   |
///                        | -o example                     |
/// macOS · Apple Clang    | clang++ -std=c++20 -Wall       | ./example
///                        | -Wextra -Wpedantic main.cpp -o |
///                        | example                        |

//! Comparison 2
/// API                    | Output and formatting          | Failure channel
/// std::cout              | ostream insertion with flags,  | Stream state and optional
///                        | locale and stream buffer       | exception mask
/// std::printf            | stdout with C variadic         | Negative return
///                        | conversions                    |
/// std::print             | Typed C++23 formatting to      | Output failure can throw
///                        | stdout or FILE*                | system_error
/// std::println           | Typed C++23 formatting with a  | Output failure can throw
///                        | newline                        | system_error
/// std::format            | Typed C++20 formatting into an | Formatting or allocation
///                        | owning string                  | exceptions
/// std::to_chars          | Numeric output into a caller-  | Result pointer and errc
///                        | owned range                    |

//! Comparison 3
/// Ownership              | Representative types           | Boundary rule
/// Exclusive              | std::unique_ptr,               | Move ownership explicitly.
///                        | std::make_unique               | Match the deleter to the
///                        |                                | acquisition API.
/// Shared                 | std::shared_ptr,               | Preserve the ownership group.
///                        | std::make_shared               | Synchronize shared mutable data
///                        |                                | separately.
/// Borrowed               | T*, T&, std::span,             | Establish owner lifetime and
///                        | std::string_view               | invalidation rules.
/// Phase-scoped           | std::pmr::monotonic_buffer_resource | Destroy clients before
///                        |                                | releasing the arena.

//! Comparison 4
/// Data structure         | Useful property                | Relevant invalidation
/// array, vector          | Contiguous elements, except    | Vector reallocation invalidates
///                        | vector<bool>                   | all handles into the old
///                        |                                | storage.
/// deque                  | Fast insertion and removal at  | End insertion invalidates
///                        | both ends                      | iterators while preserving
///                        |                                | references to existing
///                        |                                | elements.
/// list                   | Stable node identities and     | Erasure invalidates handles to
///                        | bidirectional traversal        | erased elements.
/// map, set               | Sorted traversal and           | Erasure invalidates handles to
///                        | logarithmic lookup             | erased elements.
/// unordered_map,         | Average constant-time lookup   | Rehash invalidates iterators.
/// unordered_set          |                                | References to surviving
///                        |                                | elements remain valid.

//! Comparison 5
/// Primitive              | Use                            | Synchronization contract
/// mutex and RAII lock    | Protect an invariant spanning  | All conflicting accesses use
///                        | mutable state                  | the same lock.
/// condition_variable     | Wait for a protected predicate | Recheck the predicate after a
///                        |                                | wakeup.
/// atomic with acquire    | Publish a one-way flag and     | The acquire must observe the
/// and release            | payload                        | release or a qualifying release
///                        |                                | sequence.
/// atomic with relaxed    | Maintain a standalone counter  | Atomicity and per-object
/// order                  |                                | modification order apply.
/// latch or barrier       | Coordinate one or repeated     | Match arrivals to the
///                        | phases                         | configured phase.
/// jthread and stop_token | Own worker lifetime and        | Arrange for waits and
///                        | request shutdown               | processing to observe the
///                        |                                | token.

//! Comparison 6
/// Environment            | Core path                      | Native GUI and GPU path
/// Windows                | Win32 Unicode APIs, CMD,       | Win32, SDL3 or Qt6. CUDA on
///                        | Windows PowerShell and pwsh    | NVIDIA or Vulkan where
///                        |                                | supported.
/// Linux                  | POSIX, Bash, Linux epoll and   | SDL3 or Qt6. X11 or desktop
///                        | ELF                            | portals for global shortcuts.
///                        |                                | CUDA on NVIDIA or Vulkan where
///                        |                                | supported.
/// macOS                  | POSIX, Zsh, kqueue and Mach-O  | AppKit, SDL3 or Qt6. Metal and
///                        |                                | MPS, with optional Vulkan
///                        |                                | portability.
