//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.19] StreamChunk
//! ============================================================================
/// Index category: Local API and Policy
/// Header / Library: main.cpp · guide HTTP client

//! Signature / Prototype
/// struct StreamChunk;

//! Definition and cost
/// Holds a parsed delta or terminal event from the streaming protocol. Chunk granularity follows
/// the server.

//! Parameters, return value and failure states
/// Pass an SSE data record into the parser. Treat finish and error fields separately from
/// content.
/// Produces a delta, terminal indication or a parse/contract error.

//! Platform and build
/// Windows, Linux and macOS · libcurl and nlohmann JSON
/// From the repository root: cmake --build build --target guide_5_01_19
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.01-Local-HTTP-and-Streaming/5.01.19-StreamChunk/Example.cpp
