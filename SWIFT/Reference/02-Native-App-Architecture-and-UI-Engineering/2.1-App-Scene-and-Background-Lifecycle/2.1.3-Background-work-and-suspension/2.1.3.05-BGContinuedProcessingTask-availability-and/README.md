# 2.1.3.05 BGContinuedProcessingTask availability and limits [SDK gated]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** SDK gated

**Declaration / syntax / ABI surface**

```text
BGContinuedProcessingTaskRequest
```

**Core definition:** This SDK-gated task family supports eligible user-initiated continued processing with system-managed presentation and expiration.

**Parameters return values and failures:** Check API availability and supported resources in the selected SDK. Use a resumable alternative when unavailable.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

