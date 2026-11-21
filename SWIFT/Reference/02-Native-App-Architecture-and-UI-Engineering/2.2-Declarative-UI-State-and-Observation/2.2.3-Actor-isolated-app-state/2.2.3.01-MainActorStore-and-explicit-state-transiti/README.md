# 2.2.3.01 MainActorStore and explicit state transitions [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@MainActor @Observable final class AppStore
```

**Core definition:** A main-actor store serializes presentation transitions while effects suspend outside synchronous UI updates.

**Parameters return values and failures:** Keep blocking work off the main actor. Send only immutable result values back into the store.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

