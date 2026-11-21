# 2.1.4.03 MetricKit launch and resource diagnostics [SDK gated]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** SDK gated

**Declaration / syntax / ABI surface**

```text
MXMetricManager.shared.add(subscriber)
```

**Core definition:** MetricKit delivers supported aggregate metrics and diagnostics rather than a synchronous per-request trace.

**Parameters return values and failures:** Gate by platform/SDK. Persist only necessary diagnostics and remove subscribers at the owning component's teardown.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

