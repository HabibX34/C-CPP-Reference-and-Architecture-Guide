# 2.2.1.02 @State and observable reference ownership

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@State private var store = AppStore()
```

**Core definition:** State stores the observable reference for the view identity and preserves its owner across body reevaluations.

**Parameters return values and failures:** Do not construct a replacement model inside body. Identity changes intentionally reset its state.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

