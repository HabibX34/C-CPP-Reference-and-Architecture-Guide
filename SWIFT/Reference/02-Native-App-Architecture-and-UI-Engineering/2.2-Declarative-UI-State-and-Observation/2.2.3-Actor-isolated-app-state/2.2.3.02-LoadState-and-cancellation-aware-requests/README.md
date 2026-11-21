# 2.2.3.02 LoadState and cancellation aware requests [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
enum LoadState { case idle, loading, ready, failed(String) }
```

**Core definition:** Explicit state makes loading, error and cancellation transitions testable rather than implicit booleans.

**Parameters return values and failures:** Cancel should restore an intentional state. Avoid impossible combinations such as loading and terminal error simultaneously.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

