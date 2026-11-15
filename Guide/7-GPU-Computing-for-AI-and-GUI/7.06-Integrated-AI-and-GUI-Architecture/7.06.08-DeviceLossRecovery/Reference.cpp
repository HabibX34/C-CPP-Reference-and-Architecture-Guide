//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06.08] DeviceLossRecovery
//! ============================================================================
/// Index category: Monitoring and Recovery
/// Header / Library: main.cpp · guide integration and recovery policy

//! Signature / Prototype
/// struct DeviceLossRecovery;

//! Definition and cost
/// Advances a generation counter when device state is lost so stale frame resources can be
/// rejected.

//! Parameters, return value and failure states
/// Stop submission, retire or abandon device resources under the API's loss contract, rebuild and
/// reupload.
/// Returns a new generation and rejects stale work. Stateful inference must rebuild affected
/// caches.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_7_06_08
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.06-Integrated-AI-and-GUI-Architecture/7.06.08-DeviceLossRecovery/Example.cpp
