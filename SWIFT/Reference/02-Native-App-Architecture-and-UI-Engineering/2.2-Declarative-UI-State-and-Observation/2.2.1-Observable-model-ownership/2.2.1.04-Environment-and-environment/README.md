# 2.2.1.04 @Environment and environment(_:)

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@Environment(AppStore.self) var store; RootView().environment(store)
```

**Core definition:** Environment resolves the dependency from the view hierarchy at runtime.

**Parameters return values and failures:** Missing required injection fails. Explicit optional dependencies should use an optional/default environment contract.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

