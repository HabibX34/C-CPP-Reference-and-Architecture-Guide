# 2.1.2.05 SceneSessionCoordinator and reconnect policy [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func reconnect(generation: UInt64) async
```

**Core definition:** A scene coordinator reconciles subscriptions with current activity and rejects completion from retired sessions.

**Parameters return values and failures:** Cancel the old lease before replacing it and allow repeated activation without duplicate observers.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

