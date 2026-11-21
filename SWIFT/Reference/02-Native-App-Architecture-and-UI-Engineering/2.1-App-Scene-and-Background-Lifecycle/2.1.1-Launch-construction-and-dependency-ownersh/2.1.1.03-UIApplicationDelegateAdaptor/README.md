# 2.1.1.03 UIApplicationDelegateAdaptor [iOS]

[Parent index](../README.md)

**Module / library:** SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit

**Availability:** iOS

**Declaration / syntax / ABI surface**

```text
@UIApplicationDelegateAdaptor(AppDelegate.self) var delegate
```

**Core definition:** The SwiftUI property wrapper bridges UIKit application delegate callbacks for launch integrations.

**Parameters return values and failures:** iOS only in this manual. Delegate work should complete promptly; background handler registration belongs before launch finishes.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)
- [02-App/Lifecycle.swift](../../../../../Examples/02-App/Lifecycle.swift)

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

**Primary sources:** [S09](../../../../../Sources.md#s09) [S29](../../../../../Sources.md#s29) [S30](../../../../../Sources.md#s30)

