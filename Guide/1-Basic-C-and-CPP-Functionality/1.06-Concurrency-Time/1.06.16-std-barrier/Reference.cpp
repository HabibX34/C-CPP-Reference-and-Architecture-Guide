//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.16] std::barrier
//! ============================================================================
/// Index category: Waiting and Coordination
/// Header / Library: <barrier> · C++20 standard library

//! Signature / Prototype
/// // Members of barrier<CompletionFunction>
/// constexpr explicit barrier(ptrdiff_t expected, CompletionFunction f = CompletionFunction());
/// void arrive_and_wait();
/// void arrive_and_drop();

//! Definition and cost
/// Coordinates reusable phases. Arrivals decrement the phase's expected count. The completion
/// step precedes release of blocked participants, and the next phase uses its own expected count.

//! Parameters, return value and failure states
/// Input. Choose a participant count and a suitable nonthrowing completion function if needed.
/// Use arrive_and_drop when a participant leaves future phases.
/// Outcome. arrive_and_wait contributes and blocks until the phase completes. Every phase must
/// have the intended arrivals or participants can wait indefinitely.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_16
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.16-std-barrier/Example.cpp
