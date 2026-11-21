# 4.3.2.03 interrupt terminate and escalation policy [macOS chapter scope]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** macOS chapter scope

**Declaration / syntax / ABI surface**

```text
process.interrupt(); process.terminate(); kill(pid, SIGKILL)
```

**Core definition:** A supervisor requests graceful interruption/termination, then escalates after a finite grace interval if still running.

**Parameters return values and failures:** Keep process identity owned and avoid stale-PID signalling. SIGKILL cannot run child cleanup handlers.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

