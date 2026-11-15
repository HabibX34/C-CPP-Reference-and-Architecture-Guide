//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.13] SseDecoder
//! ============================================================================
/// Index category: Callbacks and Cancellation
/// Header / Library: sse.hpp · guide SSE parser, C++20

//! Signature / Prototype
/// class SseDecoder;

//! Definition and cost
/// Buffers incomplete lines, combines data fields and emits complete server-sent events only at
/// blank boundaries.

//! Parameters, return value and failure states
/// Supply arbitrary chunks and a sink. Set a per-line and event size budget and handle CRLF.
/// Emits complete messages. Oversize and truncated streams report errors. The test covers split
/// events.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_13
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.13-SseDecoder/Example.cpp
//# Additional example: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.13-SseDecoder/02-Every-Chunk-Boundary.cpp
