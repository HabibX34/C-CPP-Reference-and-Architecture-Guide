# 2.1.3.01 BGTaskScheduler.register and submit [iOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** iOS

**Declaration / syntax / ABI surface**

```text
BGTaskScheduler.shared.register(forTaskWithIdentifier:using:launchHandler:); try BGTaskScheduler.shared.submit(request)
```

**Core definition:** Registration installs a handler for an allowed identifier; submission requests scheduling subject to system policy.

**Parameters return values and failures:** Configure permitted identifiers and capabilities. Submission can throw; earliestBeginDate is not a guaranteed launch time.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

