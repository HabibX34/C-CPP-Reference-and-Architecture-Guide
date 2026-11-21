# 2.1.3.03 BGTask.expirationHandler and setTaskCompleted [iOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** iOS

**Declaration / syntax / ABI surface**

```text
task.expirationHandler = { cancelWork() }; task.setTaskCompleted(success: result)
```

**Core definition:** Expiration requests prompt cleanup; the delivered task must receive one completion after work finishes or is stopped.

**Parameters return values and failures:** Synchronize expiration versus normal completion. Do not report success while an unjoined native worker still uses resources.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

