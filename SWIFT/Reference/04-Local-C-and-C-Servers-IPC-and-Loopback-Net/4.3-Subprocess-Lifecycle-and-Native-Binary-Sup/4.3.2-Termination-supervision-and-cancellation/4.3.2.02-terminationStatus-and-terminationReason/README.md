# 4.3.2.02 terminationStatus and terminationReason [macOS chapter scope]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** macOS chapter scope

**Declaration / syntax / ABI surface**

```text
process.terminationStatus; process.terminationReason
```

**Core definition:** Status must be interpreted alongside normal exit versus signal termination rather than assuming every integer is an app error code.

**Parameters return values and failures:** Read after termination notification. Preserve signal/cancellation classification in a full domain result.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

