//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.01.03] CommandEncoder
//! ============================================================================
/// Index category: Common Device Interface
/// Header / Library: main.cpp · guide C++20 backend contracts

//! Signature / Prototype
/// struct CommandEncoder;

//! Definition and cost
/// Records operations and their captured resources before submission. Native implementations
/// record backend commands instead of CPU callables.

//! Parameters, return value and failure states
/// Record operations in dependency order and transfer the encoder at submission.
/// Produces a batch with stable resource references. A moved batch cannot be submitted twice.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_01_03
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.01-GPU-Execution-and-Memory/7.01.03-CommandEncoder/Example.cpp
