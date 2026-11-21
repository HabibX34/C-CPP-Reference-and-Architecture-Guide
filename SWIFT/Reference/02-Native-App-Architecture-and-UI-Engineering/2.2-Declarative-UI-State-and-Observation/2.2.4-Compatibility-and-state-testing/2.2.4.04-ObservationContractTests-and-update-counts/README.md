# 2.2.4.04 ObservationContractTests and update counts [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func testObservationContract() throws
```

**Core definition:** Observation tests distinguish property invalidation from transport effects and count updates for controlled mutations.

**Parameters return values and failures:** Use isolated fixtures and rearm one-shot tracking. Avoid timing assertions tied to a display refresh.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

