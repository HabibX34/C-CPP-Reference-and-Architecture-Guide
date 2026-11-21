# 2.4.4.02 os_signpost event correlation

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
os_signpost(.begin, log: log, name: "Frame")
```

**Core definition:** Signposts correlate CPU phases and request/frame IDs in Instruments.

**Parameters return values and failures:** Balance intervals on every terminal path and avoid recording secret payloads.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

