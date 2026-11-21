# 4.3.3.03 BackendLease and app termination cleanup [design]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func close() async
```

**Core definition:** A backend lease owns child, transport and observers until explicit asynchronous teardown finishes.

**Parameters return values and failures:** Stop admission, cancel streams, terminate/join child and release contexts in dependency order. deinit cannot await this sequence.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

