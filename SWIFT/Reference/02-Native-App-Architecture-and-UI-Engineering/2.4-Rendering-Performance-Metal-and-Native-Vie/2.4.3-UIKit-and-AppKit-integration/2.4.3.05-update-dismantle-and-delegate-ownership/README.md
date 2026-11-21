# 2.4.3.05 update dismantle and delegate ownership

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
static func dismantleNSView(_ view: MTKView, coordinator: Coordinator)
```

**Core definition:** Dismantle stops display callbacks and severs delegate/resource ownership before the representable retires.

**Parameters return values and failures:** The sample pauses, clears the delegate and releases the renderer. Any external worker also needs explicit cancellation/join.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

