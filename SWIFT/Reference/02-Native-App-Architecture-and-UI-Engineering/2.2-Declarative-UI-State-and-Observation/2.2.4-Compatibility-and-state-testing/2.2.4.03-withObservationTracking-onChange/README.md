# 2.2.4.03 withObservationTracking(_:onChange:)

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
withObservationTracking({ _ = model.value }, onChange: { changed() })
```

**Core definition:** Tracking records accesses for a one-shot change notification that can be reinstalled for later observation.

**Parameters return values and failures:** Rearm deliberately after notification. The callback's execution context is not automatically the main actor.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

