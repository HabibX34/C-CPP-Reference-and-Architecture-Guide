# 2.1.1.05 AppCompositionRoot and launch dependency graph [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@State private var store = AppStore()
```

**Core definition:** The composition root owns concrete repositories, services and UI stores and injects them into scenes.

**Parameters return values and failures:** Construct each durable dependency once for its intended lifetime. Report initialization failures through an explicit launch state.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

