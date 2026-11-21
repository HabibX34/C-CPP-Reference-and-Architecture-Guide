# 4.3.3.02 BackendReadinessProbe and startup timeout [design]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
let deadline = ContinuousClock.now.advanced(by: .seconds(5))
```

**Core definition:** Readiness probing waits for a bounded framed record and validates the announced endpoint/capability.

**Parameters return values and failures:** Successful Process.run is not backend readiness. Retire the child if startup times out or the record is malformed.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

