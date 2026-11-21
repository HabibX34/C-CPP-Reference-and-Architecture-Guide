# 2.2.2.05 RenderState and immutable view snapshots [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct RenderState: Sendable, Equatable
```

**Core definition:** A render snapshot transfers immutable values to the UI without exposing mutable worker or persistence objects.

**Parameters return values and failures:** Validate and coalesce before publishing. Include a generation/sequence when snapshot order matters.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

