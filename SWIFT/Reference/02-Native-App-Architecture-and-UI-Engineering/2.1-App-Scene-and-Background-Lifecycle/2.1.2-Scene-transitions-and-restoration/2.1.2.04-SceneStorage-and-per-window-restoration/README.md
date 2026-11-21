# 2.1.2.04 SceneStorage and per window restoration

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@SceneStorage("selectedTab") private var tab = "reference"
```

**Core definition:** SceneStorage persists small restorable scene values rather than arbitrary application object graphs.

**Parameters return values and failures:** Use stable keys and supported value types. It is not secure credential storage or a transactional database.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

