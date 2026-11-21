# 2.1.1.01 @main App and Scene

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@main struct ReferenceApp: App { var body: some Scene }
```

**Core definition:** The App entry constructs the scene graph; dependencies owned here can outlive individual views.

**Parameters return values and failures:** Use one @main per executable target. Avoid network waits or heavy migrations in synchronous initialization.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

