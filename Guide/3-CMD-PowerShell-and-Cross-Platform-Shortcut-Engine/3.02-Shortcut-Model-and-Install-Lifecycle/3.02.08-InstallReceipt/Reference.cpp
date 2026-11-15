//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.02.08] InstallReceipt
//! ============================================================================
/// Index category: Preview Install and Recovery
/// Header / Library: main.cpp · guide C++20 configuration and transaction

//! Signature / Prototype
/// struct InstallReceipt;

//! Definition and cost
/// Records the target and exact before/after bytes for a reversible operation in the example. A
/// deployed installer can persist a bounded versioned receipt privately.

//! Parameters, return value and failure states
/// Capture before state, including absence, and after state only for the committed file. Keep
/// receipts free of unrelated environment data.
/// The receipt identifies the owned update. A mismatch during uninstall requires reconciliation.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_3_02_08
//# Complete program: Guide/3-CMD-PowerShell-and-Cross-Platform-Shortcut-Engine/3.02-Shortcut-Model-and-Install-Lifecycle/3.02.08-InstallReceipt/Example.cpp
