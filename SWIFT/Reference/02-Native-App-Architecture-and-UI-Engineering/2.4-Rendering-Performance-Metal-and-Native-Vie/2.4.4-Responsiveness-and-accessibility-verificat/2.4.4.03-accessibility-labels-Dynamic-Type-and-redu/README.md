# 2.4.4.03 accessibility labels Dynamic Type and reduced motion

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
.accessibilityLabel("Blue sample region"); @Environment(\.accessibilityReduceMotion)
```

**Core definition:** Accessibility exposes meaning and user rendering preferences that are otherwise absent from a raw drawing surface.

**Parameters return values and failures:** Test VoiceOver, large text and reduced motion. A visual-only performance optimization must preserve interaction semantics.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

