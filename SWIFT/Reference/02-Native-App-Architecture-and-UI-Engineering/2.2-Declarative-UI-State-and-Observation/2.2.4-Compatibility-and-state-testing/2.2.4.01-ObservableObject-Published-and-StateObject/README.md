# 2.2.4.01 ObservableObject @Published and @StateObject

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
final class LegacyStore: ObservableObject { @Published var value = 0 }; @StateObject var store
```

**Core definition:** The compatibility model publishes object changes and StateObject owns a stable instance for a view identity.

**Parameters return values and failures:** Use when supporting older deployment targets. Avoid two wrappers independently owning equivalent logical state.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

