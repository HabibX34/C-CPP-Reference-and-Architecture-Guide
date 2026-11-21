# 4.3.2.04 waitpid kill and process groups [POSIX host gated]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** POSIX host gated

**Declaration / syntax / ABI surface**

```text
pid_t waitpid(pid_t, int*, int); int kill(pid_t, int)
```

**Core definition:** POSIX wait reaps a child and exposes wait-status macros; process groups require deliberate creation and signalling policy.

**Parameters return values and failures:** Handle EINTR and never block a cooperative executor. A negative process-group kill target is not the same as one child PID.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

