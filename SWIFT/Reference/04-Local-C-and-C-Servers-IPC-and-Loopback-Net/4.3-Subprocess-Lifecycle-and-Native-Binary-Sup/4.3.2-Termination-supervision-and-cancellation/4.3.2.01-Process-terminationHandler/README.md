# 4.3.2.01 Process.terminationHandler [macOS chapter scope]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** macOS chapter scope

**Declaration / syntax / ABI surface**

```text
process.terminationHandler = { child in gate.resolve(child.terminationStatus) }
```

**Core definition:** The observer captures terminal status even if the child exits before the async waiter is installed.

**Parameters return values and failures:** The completion gate stores an early result and resumes at most once. Install before run.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

