# 2.4.1.04 DirtyRegionPolicy and update coalescing [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func invalidate(region: CGRect)
```

**Core definition:** A dirty-region policy merges changes and computes only required content before scheduling one UI update.

**Parameters return values and failures:** Cap pending geometry and coalesce superseded state. Preserve lossless command ordering separately from visual snapshots.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

