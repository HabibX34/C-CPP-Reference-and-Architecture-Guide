# 2.2.2.02 ForEach id and stable collection identity

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
ForEach(records, id: \.id) { record in }
```

**Core definition:** Stable IDs let reconciliation preserve row-local state across ordering and content changes.

**Parameters return values and failures:** IDs must be unique and persistent for logical items. Array offsets are unsafe identities when elements can move.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

