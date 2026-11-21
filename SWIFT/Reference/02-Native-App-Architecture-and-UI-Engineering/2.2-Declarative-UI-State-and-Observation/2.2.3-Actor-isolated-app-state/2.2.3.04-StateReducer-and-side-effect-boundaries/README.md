# 2.2.3.04 StateReducer and side effect boundaries [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func reduce(state: State, action: Action) -> State
```

**Core definition:** A pure reducer computes transitions without launching transports or reading clocks.

**Parameters return values and failures:** Effects return new actions with IDs. Test the state transition separately from effect delivery order.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

