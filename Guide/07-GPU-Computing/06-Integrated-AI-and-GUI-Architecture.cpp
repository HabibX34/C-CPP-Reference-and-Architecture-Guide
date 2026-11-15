//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.06] Integrated AI and GUI Architecture
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Compute to Render Ownership

//! ================================================================
//! [7.06.01] GpuTensorInterop
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct GpuTensorInterop;
///
//! Core Definition
/// Carries an owned compute resource and the dependency that makes its data consumable. The native
/// SDL example binds one buffer across compute and graphics passes.
//! Parameters and Return Value
/// Validate backend identity, dtype, layout, byte size and visibility. Use an explicit copy if
/// providers cannot share the resource.
/// Returns a frame-consumable resource or reports a contract error.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.06.02] FrameGraph
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct FrameGraph;
///
//! Core Definition
/// Schedules upload, compute and graphics consumption in dependency order. The example tests
/// sequence ordering and resource ownership.
//! Parameters and Return Value
/// Record read/write roles and tie resources to submission lifetime. Insert native barriers for the
/// chosen API.
/// Produces an ordered batch or a validation failure.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.06.03] PresentationFence
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct PresentationFence;
///
//! Core Definition
/// Records separate GPU and presentation retirement evidence in the portable design. Native APIs
/// have different swapchain lifetime mechanisms.
//! Parameters and Return Value
/// Use a queue-work fence and explicit present retirement when reusing presentation resources.
/// Reports reusable only after both required conditions hold.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! Multi Backend Routing

//! ================================================================
//! [7.06.04] BackendCapabilities
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct BackendCapabilities;
///
//! Core Definition
/// Describes the result of probing required compute and GUI features. The advertised list is
/// platform-dependent.
//! Parameters and Return Value
/// Probe format, queue, precision, memory and presentation support at runtime. Avoid selecting by
/// OS name alone.
/// Carries capability facts for the selector.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.06.05] BackendSelector
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct BackendSelector;
///
//! Core Definition
/// Chooses a compatible backend in a deterministic preference order.
//! Parameters and Return Value
/// Pass probed candidates and required capabilities. Choose compute-only and render-sharing modes
/// explicitly.
/// Returns a selected candidate or the documented fallback.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.06.06] CpuFallbackPolicy
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct CpuFallbackPolicy;
///
//! Core Definition
/// Chooses the CPU reference path when a suitable accelerator is absent. It preserves functional
/// behavior under a smaller workload budget.
//! Parameters and Return Value
/// Check CPU work and latency limits before admission. Surface the active backend in diagnostics.
/// Returns an allowed fallback or a resource refusal.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! Monitoring and Recovery

//! ================================================================
//! [7.06.07] GpuProfiler
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct GpuProfiler;
///
//! Core Definition
/// Distinguishes host wall time from device events. The portable fixture records host duration
/// only.
//! Parameters and Return Value
/// Warm up, measure repeated runs and track transfer, compute and present independently.
/// Returns timing measurements with an explicit scope and unit.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.06.08] DeviceLossRecovery
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct DeviceLossRecovery;
///
//! Core Definition
/// Advances a generation counter when device state is lost so stale frame resources can be
/// rejected.
//! Parameters and Return Value
/// Stop submission, retire or abandon device resources under the API's loss contract, rebuild and
/// reupload.
/// Returns a new generation and rejects stale work. Stateful inference must rebuild affected
/// caches.
//# Complete example  Guide/Examples/gpu_core/main.cpp

//! ================================================================
//! [7.06.09] CrossBackendValidation
/// Header / Library  main.cpp · guide integration and recovery policy
///
//! Signature / Prototype
/// struct CrossBackendValidation;
///
//! Core Definition
/// Compares backend results against the CPU reference using a numerical error contract. It tests
/// invalid sizes and lifecycle transitions separately.
//! Parameters and Return Value
/// Run varied and non-tile-aligned sizes with known seeds. Record dtype, tolerance and
/// driver/toolchain versions.
/// Returns pass/fail. The portable CPU test does not certify a real driver.
//# Complete example  Guide/Examples/gpu_core/main.cpp
