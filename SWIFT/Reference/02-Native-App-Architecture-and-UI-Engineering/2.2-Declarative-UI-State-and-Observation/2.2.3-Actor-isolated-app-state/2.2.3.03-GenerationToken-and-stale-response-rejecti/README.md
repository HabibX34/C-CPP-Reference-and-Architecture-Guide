# 2.2.3.03 GenerationToken and stale response rejection [design]

[Parent index](../README.md)

**Module / library:** SwiftUI, Observation; Combine for compatibility models

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
generation &+= 1; let ticket = generation
```

**Core definition:** A generation identifies the newest request; comparison after await prevents stale commits.

**Parameters return values and failures:** Counter wraparound must be excluded for the bounded lifetime or handled explicitly. Task cancellation alone is insufficient.

**Complete implementation files**

- [02-App/Application.swift](../../../../../Examples/02-App/Application.swift)

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

**Primary sources:** [S06](../../../../../Sources.md#s06) [S31](../../../../../Sources.md#s31)

