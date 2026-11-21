# 2.2.2.03 EquatableView and equatable()

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
EquatableView(content: view); view.equatable()
```

**Core definition:** Equatability can let SwiftUI avoid unnecessary recomputation for equal inputs.

**Parameters return values and failures:** Equality must reflect all relevant visible state. Measure benefit; it does not repair side effects or unstable identity.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

