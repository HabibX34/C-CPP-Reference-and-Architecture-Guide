# 2.2.4.02 @ObservedObject and @EnvironmentObject

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@ObservedObject var store: LegacyStore; @EnvironmentObject var store: LegacyStore
```

**Core definition:** These wrappers observe an existing owner or an injected ancestor rather than create a new state owner.

**Parameters return values and failures:** Missing environment objects fail at runtime. The model must still respect UI actor isolation.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

