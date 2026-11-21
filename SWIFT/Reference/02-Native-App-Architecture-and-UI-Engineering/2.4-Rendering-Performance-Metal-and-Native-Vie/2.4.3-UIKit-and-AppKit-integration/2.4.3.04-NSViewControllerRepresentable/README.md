# 2.4.3.04 NSViewControllerRepresentable [macOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** macOS

**Declaration / syntax / ABI surface**

```text
NSViewControllerRepresentable
```

**Core definition:** A native AppKit controller can own complex responder-chain and document behaviors behind the SwiftUI adapter.

**Parameters return values and failures:** Define which layer owns window/controller lifetime. Disconnect retained closures on teardown.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

