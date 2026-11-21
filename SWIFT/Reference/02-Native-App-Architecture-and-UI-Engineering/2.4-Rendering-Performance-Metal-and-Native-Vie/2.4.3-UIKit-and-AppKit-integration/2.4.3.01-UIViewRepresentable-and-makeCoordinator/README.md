# 2.4.3.01 UIViewRepresentable and makeCoordinator() [iOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** iOS

**Declaration / syntax / ABI surface**

```text
func makeUIView(context: Context) -> MTKView; func makeCoordinator() -> Coordinator
```

**Core definition:** The UIKit representable creates a native view and a stable delegate owner for its SwiftUI identity.

**Parameters return values and failures:** iOS target. SwiftUI controls layout; configure content and behavior instead of fighting frame/transform management.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

