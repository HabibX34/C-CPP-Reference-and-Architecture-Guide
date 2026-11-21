# 2.2.2.04 Transaction withAnimation and animation(_:value:)

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
withAnimation(.easeInOut) { state = next }; Transaction(animation: nil)
```

**Core definition:** Transactions associate animation policy with state changes and propagate through view updates.

**Parameters return values and failures:** Avoid implicit animation for expensive or accessibility-sensitive transitions. Reduced-motion policy can select a different path.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

