# 2.4.2.05 FrameResources and bounded frames in flight [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct FrameResources
```

**Core definition:** A bounded resource pool associates each frame's writable buffers with one completion lease.

**Parameters return values and failures:** Do not signal availability before GPU completion. A failed command must also retire its lease exactly once.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

