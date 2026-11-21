# 2.4.2.04 MTLCommandQueue and MTLCommandBuffer completion

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
device.makeCommandQueue(); commandBuffer.addCompletedHandler { buffer in }
```

**Core definition:** A queue submits command buffers; completion establishes when referenced mutable resources may be reused.

**Parameters return values and failures:** Handle command creation failure and GPU errors. Never wait synchronously for completion on the UI thread.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

