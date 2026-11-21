# 2.2.1.05 Binding get set and transaction

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
Binding(get: { value }, set: { value = $0 })
```

**Core definition:** A binding is a pair of accessors carrying update/transaction behavior, not an owning snapshot.

**Parameters return values and failures:** Accessors must respect isolation and valid collection identity. Avoid capturing an index that can become stale.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

