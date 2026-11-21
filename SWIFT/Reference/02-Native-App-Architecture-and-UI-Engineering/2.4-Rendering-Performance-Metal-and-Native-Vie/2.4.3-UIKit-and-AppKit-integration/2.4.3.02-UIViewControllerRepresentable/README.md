# 2.4.3.02 UIViewControllerRepresentable [iOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** iOS

**Declaration / syntax / ABI surface**

```text
UIViewControllerRepresentable
```

**Core definition:** The controller adapter connects UIKit controller containment, presentation and coordinator callbacks to SwiftUI.

**Parameters return values and failures:** Observe controller lifecycle rather than guessing it from body evaluations. Tear down external observers and delegates.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

