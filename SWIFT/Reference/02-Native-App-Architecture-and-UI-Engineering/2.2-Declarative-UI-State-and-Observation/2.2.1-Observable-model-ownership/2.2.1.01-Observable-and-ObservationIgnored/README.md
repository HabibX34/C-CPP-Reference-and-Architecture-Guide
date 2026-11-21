# 2.2.1.01 @Observable and @ObservationIgnored

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@Observable @MainActor final class AppStore; @ObservationIgnored var generation
```

**Core definition:** Observation instruments property access and mutation; ignored bookkeeping does not cause observation invalidations.

**Parameters return values and failures:** The macro does not establish concurrency isolation. Mutable presentation state remains MainActor-owned.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

