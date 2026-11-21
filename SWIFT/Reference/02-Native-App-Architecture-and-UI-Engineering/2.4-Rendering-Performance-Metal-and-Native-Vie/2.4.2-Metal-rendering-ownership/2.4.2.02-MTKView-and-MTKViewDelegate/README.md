# 2.4.2.02 MTKView and MTKViewDelegate

[Parent index](../README.md)

**Module / library:** SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
MTKView; MTKViewDelegate.draw(in:)
```

**Core definition:** MTKView owns drawable acquisition and invokes the renderer according to its paused/display policy.

**Parameters return values and failures:** currentDrawable or render-pass descriptor can be nil. Retain the delegate elsewhere because delegate ownership is not your resource manager.

**Complete implementation files**

- [02-App/Rendering.swift](../../../../../Examples/02-App/Rendering.swift)
- [02-App/NativeControllers.swift](../../../../../Examples/02-App/NativeControllers.swift)

**Verification:** Display NativeMetalView, resize repeatedly and remove/reinsert it. Confirm the renderer is released, callbacks stop after dismantle, no waitUntilCompleted blocks the main thread, and accessible labels remain useful.

**Primary sources:** [S34](../../../../../Sources.md#s34) [S35](../../../../../Sources.md#s35) [S36](../../../../../Sources.md#s36)

