# 2.2.2.01 View.body and dependency tracking

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
var body: some View
```

**Core definition:** Body evaluation reads dependencies and returns a value description for reconciliation.

**Parameters return values and failures:** Keep it pure and cheap. Starting I/O or mutating state while evaluating body can create update loops.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

