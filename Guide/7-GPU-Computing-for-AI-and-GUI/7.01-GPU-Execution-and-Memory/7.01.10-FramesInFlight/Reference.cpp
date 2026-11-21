//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.10] FramesInFlight
//! ============================================================================
/// Index category: Buffer Layout and Scheduling
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// class FramesInFlight;

//! Definition and cost
/// Bounds submitted but unretired frames. Latency and allocation pressure increase with more
/// queued work.

//! Parameters, return value and failure states
/// Choose a positive limit and retire completed fences. Keep presentation lifetime separate where
/// necessary.
/// Returns admission success or backpressure.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_10
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.10-FramesInFlight/Example.cpp
