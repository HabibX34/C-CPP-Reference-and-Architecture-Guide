//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06.03] PresentationFence
//! ============================================================================
/// Index category: Compute to Render Ownership
/// Header / Library: main.cpp · guide integration and recovery policy

//! Signature / Prototype
/// struct PresentationFence;

//! Definition and cost
/// Records separate GPU and presentation retirement evidence in the portable design. Native APIs
/// have different swapchain lifetime mechanisms.

//! Parameters, return value and failure states
/// Use a queue-work fence and explicit present retirement when reusing presentation resources.
/// Reports reusable only after both required conditions hold.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_06_03
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.06-Integrated-AI-and-GUI-Architecture/7.06.03-PresentationFence/Example.cpp
