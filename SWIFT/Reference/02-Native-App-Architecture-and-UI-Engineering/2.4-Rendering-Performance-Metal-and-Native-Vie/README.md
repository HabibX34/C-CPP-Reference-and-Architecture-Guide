# 2.4 Rendering Performance Metal and Native View Bridges

[Parent index](../README.md)

SwiftUI invalidation, CPU drawing, GPU command submission and display presentation are distinct stages. Canvas records immediate drawing into a GraphicsContext; drawingGroup can introduce an offscreen texture and extra bandwidth. A static scene should not request an uninterrupted display loop unless its content changes. Coalesce state updates before expensive geometry work.

Metal resources have an owner, storage mode and completion point. Shared storage does not remove the CPU/GPU data-race problem: the CPU must not rewrite an in-flight region. A bounded pool of frame resources releases a slot only when the command buffer completes, including failure. Managed storage requires the documented synchronization operations; private storage normally needs GPU copies. The supplied clear renderer owns no mutable per-frame buffers and therefore avoids a CPU-side in-flight wait entirely.

A representable is a lifecycle adapter. make creates the native view once for its identity, update applies idempotent state changes, a coordinator owns delegates/subscriptions, and dismantle disconnects them. SwiftUI owns layout of the represented view; do not fight its frame and transform assignments. Do not mutate SwiftUI state synchronously from a native update callback if that causes a recursive update cycle.

Accessibility belongs in the rendering contract: Canvas content needs meaningful accessible semantics, Dynamic Type changes must not clip text, and reduced motion should select an alternative animation policy. Profile both the CPU encoder and GPU timeline before optimizing. A low CPU submission time does not prove a frame met its presentation deadline.

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

- [2.4.1 SwiftUI rendering surfaces](2.4.1-SwiftUI-rendering-surfaces/README.md)
- [2.4.2 Metal rendering ownership](2.4.2-Metal-rendering-ownership/README.md)
- [2.4.3 UIKit and AppKit integration](2.4.3-UIKit-and-AppKit-integration/README.md)
- [2.4.4 Responsiveness and accessibility verification](2.4.4-Responsiveness-and-accessibility-verificat/README.md)
