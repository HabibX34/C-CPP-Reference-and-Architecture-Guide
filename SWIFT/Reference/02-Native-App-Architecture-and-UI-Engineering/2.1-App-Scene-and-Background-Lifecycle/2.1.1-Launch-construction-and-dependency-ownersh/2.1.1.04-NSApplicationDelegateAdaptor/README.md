# 2.1.1.04 NSApplicationDelegateAdaptor [macOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** macOS

**Declaration / syntax / ABI surface**

```text
@NSApplicationDelegateAdaptor(AppDelegate.self) var delegate
```

**Core definition:** The wrapper exposes AppKit application callbacks while SwiftUI remains the app entry point.

**Parameters return values and failures:** macOS target only. Keep process termination policy separate from window disappearance.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

