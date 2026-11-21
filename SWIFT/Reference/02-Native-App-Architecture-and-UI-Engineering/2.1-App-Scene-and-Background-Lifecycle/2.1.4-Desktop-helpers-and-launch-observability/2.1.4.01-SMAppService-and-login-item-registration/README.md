# 2.1.4.01 SMAppService and login item registration [macOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** macOS

**Declaration / syntax / ABI surface**

```text
try SMAppService.mainApp.register(); try await SMAppService.mainApp.unregister()
```

**Core definition:** ServiceManagement registers supported login/service components and exposes user approval state.

**Parameters return values and failures:** macOS only. Handle denied or approval-required status and bundle identifiers correctly; do not hand-edit login databases.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

