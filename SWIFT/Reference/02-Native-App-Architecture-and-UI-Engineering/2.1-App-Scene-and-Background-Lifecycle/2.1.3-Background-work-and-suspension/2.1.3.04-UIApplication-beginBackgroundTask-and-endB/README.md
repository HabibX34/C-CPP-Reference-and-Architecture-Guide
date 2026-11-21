# 2.1.3.04 UIApplication.beginBackgroundTask and endBackgroundTask [iOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** iOS

**Declaration / syntax / ABI surface**

```text
UIApplication.shared.beginBackgroundTask(withName:expirationHandler:); UIApplication.shared.endBackgroundTask(identifier)
```

**Core definition:** A short background assertion lets existing foreground work finish during a transition.

**Parameters return values and failures:** Check invalid identifiers and end every valid grant. It does not schedule later work or remove iOS execution restrictions.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

