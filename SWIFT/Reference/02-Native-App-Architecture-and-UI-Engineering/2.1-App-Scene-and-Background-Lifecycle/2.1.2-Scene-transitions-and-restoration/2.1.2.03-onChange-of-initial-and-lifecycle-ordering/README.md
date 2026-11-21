# 2.1.2.03 onChange(of:initial:_:) and lifecycle ordering

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
.onChange(of: scenePhase) { old, new in }
```

**Core definition:** The iOS 17/macOS 14 overload observes value transitions and optionally initial delivery.

**Parameters return values and failures:** Keep handlers short and idempotent. Do not assume ordering against independent delegate and transport callbacks.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

