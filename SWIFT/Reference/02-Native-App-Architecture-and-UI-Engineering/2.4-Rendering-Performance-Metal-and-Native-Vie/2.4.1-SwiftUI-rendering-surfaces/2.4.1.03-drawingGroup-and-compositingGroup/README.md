# 2.4.1.03 drawingGroup and compositingGroup

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
view.drawingGroup(); view.compositingGroup()
```

**Core definition:** Grouping can alter offscreen rendering and compositing, adding textures and bandwidth as well as reducing repeated work.

**Parameters return values and failures:** Measure CPU and GPU behavior before enabling. Effects can change color, opacity and memory costs.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

