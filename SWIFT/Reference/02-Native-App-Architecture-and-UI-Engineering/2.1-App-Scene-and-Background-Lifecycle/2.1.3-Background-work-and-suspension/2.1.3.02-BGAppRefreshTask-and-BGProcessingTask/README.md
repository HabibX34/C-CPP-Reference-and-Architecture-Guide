# 2.1.3.02 BGAppRefreshTask and BGProcessingTask [iOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** iOS

**Declaration / syntax / ABI surface**

```text
BGAppRefreshTask; BGProcessingTask
```

**Core definition:** Refresh tasks support short update work; processing tasks represent longer eligible maintenance with declared conditions.

**Parameters return values and failures:** A grant is finite and can expire. Persist resumable checkpoints and avoid pretending either task is a persistent local server.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

