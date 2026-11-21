# 2.4.3.03 NSViewRepresentable [macOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** macOS

**Declaration / syntax / ABI surface**

```text
func makeNSView(context: Context) -> MTKView
```

**Core definition:** The AppKit representable provides equivalent create/update/dismantle ownership on macOS.

**Parameters return values and failures:** Keep native view access on the main actor. A view moving between windows may require updated scale/resources.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

